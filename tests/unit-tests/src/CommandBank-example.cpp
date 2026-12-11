/*

    Copyright 2001 - 2017  Markus Peura, Finnish Meteorological Institute (First.Last@fmi.fi)


    This file is part of Rack for C++.

    Rack is free software: you can redistribute it and/or modify
    it under the terms of the GNU Lesser Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    any later version.

    Rack is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Lesser Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Rack.  If not, see <http://www.gnu.org/licenses/>.

 */
/*

REQUIRE: drain/{Log,Caster,Castable,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE: drain/util/{BeanLike,FlagBase,FileInfo,FilePath,Input,Output,StatusFlags,StringMapper,TextReader,JSON}.cpp
REQUIRE: drain/prog/{Context,Command,CommandBank,CommandBankUtils,Program}.cpp

FLAGS: -fopenmp

so:
rm *.o  # ensure OpenMp
FLAGS='-fopenmp' pikamake.sh drain/examples/Command-example.cpp

g++ -fopenmp -I. drain/?*?/{Log,Caster,Castable,RegExp,StringTools,StringMapper,Variable,JSONwriter,CommandBank,CommandBankUtils}.cpp drain/examples/Command-example.cpp -o Command-example

 */
#include <cstring>
#include <iostream>
#include <list>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/prog/Command.h>
#include <drain/prog/CommandBank.h>
#include <drain/prog/CommandBankUtils.h>
#include <drain/prog/Program.h>
#include <drain/util/Test.h>

using namespace drain;

/// Record of the executed commands: the commands add a line here instead of printing
static std::list<std::string> trace;

struct CmdExampleEcho : public SimpleCommand<std::string> {

	CmdExampleEcho() : SimpleCommand<std::string>(__FUNCTION__, "Echoes something", "text", "none") {
	};

	void exec() const {
		trace.push_back(getName() + ':' + value);
		std::cout << this->value << std::endl;
	}
};

struct CmdExampleAdd : public BasicCommand {

	CmdExampleAdd() : BasicCommand(__FUNCTION__, "Adds") {
		getParameters().link("a", a = 1);
		getParameters().link("b", b = 2.5);
	};

	CmdExampleAdd(const CmdExampleAdd & cmd) : BasicCommand(cmd) {
		getParameters().copyStruct(cmd.getParameters(), cmd, *this);
	};

	int a;
	double b;

	void exec() const {
		std::stringstream sstr;
		sstr << getName() << ':' << a << ',' << b;
		trace.push_back(sstr.str());
		std::cout << sstr.str() << std::endl;
	}
};

/// Executes a command line in a bank. The commands are cloned for the execution.
static
void runCommandLine(CommandBank & bank, const std::string & cmdLine){
	Context ctx;
	Script script;
	bank.scriptify(cmdLine, script);
	Program prog(ctx);
	bank.append(script, prog);
	Cloner<Context,Context> contextCloner;
	bank.run(prog, contextCloner);
}

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Checks the command registry: adding, keys, scripts and running.
/**
 *  CommandBank is the core of the command line interface of Rack.
 */
void run_tests(){

	CommandBank bank;

	// Adding commands
	DRAIN_TEST("initially empty", expectEqual, bank.getMap().size(), 0);

	CmdExampleEcho & echo = bank.add<CmdExampleEcho>("echo", 'e');
	CmdExampleAdd & add = bank.add<CmdExampleAdd>("add");
	DRAIN_TEST("add: size", expectEqual, bank.getMap().size(), 2);
	DRAIN_TEST("add: has", expectTrue, bank.has("echo"));
	DRAIN_TEST("add: has the other", expectTrue, bank.has("add"));
	DRAIN_TEST("add: no such command", expectFalse, bank.has("subtract"));
	DRAIN_TEST("add: returns the source", expectTrue, &bank.get("echo") == &echo);
	DRAIN_TEST("add: source, parameters", expectEqual, add.a, 1);

	// Brief keys
	DRAIN_TEST("brief key: alias exists", expectTrue, bank.hasAlias('e'));
	DRAIN_TEST("brief key: alias is resolved", expectEqual, bank.resolve("e"), "echo");
	DRAIN_TEST("brief key: command found by alias", expectTrue, bank.has("e"));
	DRAIN_TEST("brief key: no alias for add", expectFalse, bank.hasAlias('a'));
	bank.setBriefKey('A', "add");
	DRAIN_TEST("brief key: set later", expectEqual, bank.resolve("A"), "add");

	// Setting the source: affects the commands run afterwards
	bank.defaultCmdKey = "echo";
	echo.value = "source value";

	// Scripts: command lines split to (command, arguments)
	{
		Script script;
		bank.scriptify("--echo hello --add 3,4", script);
		DRAIN_TEST("script: number of commands", expectEqual, script.size(), 2);
		DRAIN_TEST("script: first command", expectEqual, script.front().first, "echo");
		DRAIN_TEST("script: first arguments", expectEqual, script.front().second, "hello");
		DRAIN_TEST("script: second command", expectEqual, script.back().first, "add");
		DRAIN_TEST("script: second arguments", expectEqual, script.back().second, "3,4");
	}

	{
		Script script;
		bank.scriptify("plain", script);
		DRAIN_TEST("script: plain argument goes to the default command", expectEqual, script.front().first, "echo");
		DRAIN_TEST("script: plain argument", expectEqual, script.front().second, "plain");
	}

	{
		const char *argv[] = {"prog", "--echo", "A", "-e", "B", "--add", "a=9"};
		Script script;
		bank.scriptify(7, argv, script);
		DRAIN_TEST("script: argv, number of commands", expectEqual, script.size(), 3);
		DRAIN_TEST("script: argv, brief key resolved", expectEqual, (++script.begin())->first, "echo");
		DRAIN_TEST("script: argv, second arguments", expectEqual, (++script.begin())->second, "B");
		DRAIN_TEST("script: argv, named parameter", expectEqual, script.back().second, "a=9");
	}

	// Running: commands are cloned and executed, the sources are not changed
	trace.clear();
	runCommandLine(bank, "--echo hello --add 3,4");
	DRAIN_TEST("run: number of executed commands", expectEqual, trace.size(), 2);
	DRAIN_TEST("run: first", expectEqual, trace.front(), "CmdExampleEcho:hello");
	DRAIN_TEST("run: second", expectEqual, trace.back(), "CmdExampleAdd:3,4");
	DRAIN_TEST("run: source not changed by the execution", expectEqual, add.a, 1);
	DRAIN_TEST("run: source not changed by the execution, echo", expectEqual, echo.value, "source value");

	trace.clear();
	runCommandLine(bank, "--add b=1");
	DRAIN_TEST("run: default value of the other parameter", expectEqual, trace.front(), "CmdExampleAdd:1,1");

	// A source modified by the user is the starting point of each clone
	add.a = 10;
	trace.clear();
	runCommandLine(bank, "--add b=1");
	DRAIN_TEST("run: modified source", expectEqual, trace.front(), "CmdExampleAdd:10,1");

	trace.clear();
	runCommandLine(bank, "--echo");
	// By design: a command given without its argument at the end of the command line is handled like an explicit empty
	// argument ('--echo ""'), see Command::setParameters(): a string is cleared, a bool is set false, and for
	// other types the empty argument is skipped with a warning, so the value of the source remains (see '--add' below).
	DRAIN_TEST("run: command without arguments gets an empty value", expectEqual, trace.front(), "CmdExampleEcho:");

	trace.clear();
	runCommandLine(bank, "--add");
	DRAIN_TEST("run: numeric command without arguments keeps the source values", expectEqual, trace.front(), "CmdExampleAdd:10,2.5");

	trace.clear();
	runCommandLine(bank, "-e short");
	DRAIN_TEST("run: brief key", expectEqual, trace.front(), "CmdExampleEcho:short");

	trace.clear();
	runCommandLine(bank, "plain");
	DRAIN_TEST("run: plain argument", expectEqual, trace.front(), "CmdExampleEcho:plain");

	// Unknown commands
	{
		bool thrown = false;
		try {
			Context ctx;
			Script script;
			bank.scriptify("--nosuch 1", script);
			Program prog(ctx);
			bank.append(script, prog);
		}
		catch (const std::exception & e){
			thrown = true;
		}
		DRAIN_TEST("unknown command: exception", expectTrue, thrown);
	}

	// Help text of a command
	{
		std::stringstream sstr;
		bank.help("add", sstr);
		const std::string help = sstr.str();
		DRAIN_TEST("help: usage line with the brief key", expectEqual, help.substr(0, 17), "--add, -A <a>,<b>");
		DRAIN_TEST("help: description", expectTrue, help.find("Adds") != std::string::npos);
		DRAIN_TEST("help: parameter a", expectTrue, help.find("- a (10) [int32]") != std::string::npos);
		DRAIN_TEST("help: parameter b", expectTrue, help.find("- b (2.5) [double]") != std::string::npos);
	}

	// Commands can refer back to the bank, like help: external instances
	{
		struct CmdExampleCount : public BasicCommand {
			CmdExampleCount(const CommandBank & bank) : BasicCommand(__FUNCTION__, "Counts the commands"), bank(bank) {};
			void exec() const {
				trace.push_back(std::string("count:") + str(bank.getMap().size()));
			}
			const CommandBank & bank;
		};
		CmdExampleCount counter(bank);
		bank.addExternal(counter, "count", 'c');
		DRAIN_TEST("external: has", expectTrue, bank.has("count"));
		trace.clear();
		runCommandLine(bank, "--count");
		DRAIN_TEST("external: executed, refers to the bank", expectEqual, trace.front(), "count:3");
	}
}

int main(int argc, const char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	CommandBank bank;
	bank.add<CmdExampleEcho>("echo", 'e');
	bank.add<CmdExampleAdd>("add", 'a');
	bank.defaultCmdKey = "echo";

	CmdHelp help(bank);
	bank.addExternal(help, "help", 'h');

	if (argc == 1){
		std::cerr << "Command registry example\n";
		std::cerr << "Usage:   " << argv[0] << " test\n";
		std::cerr << "         " << argv[0] << " <cmd> [<params>]  <cmd2> [<params2>] ...  \n";
		std::cerr << "Example: " << argv[0] << " --echo Dolly --add 3,4\n";
		std::cerr << "Commands: \n";
		bank.get("help").exec();
		return 1;
	}

	Context ctx;
	Script script;
	bank.scriptify(argc, argv, script);
	Program prog(ctx);
	bank.append(script, prog);
	Cloner<Context,Context> contextCloner;
	bank.run(prog, contextCloner);

	return 0;
}
