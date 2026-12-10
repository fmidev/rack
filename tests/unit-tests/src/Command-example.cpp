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

REQUIRE: drain/{Log,Caster,Castable,Reference,RegExp,StringTools,Sprinter,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE: drain/util/{BeanLike,FlagBase,FilePath,FileInfo,JSON,Input,Output,StatusFlags,StringMapper,TextReader}.cpp
REQUIRE: drain/prog/{Command,Context,CommandBank,CommandBankUtils,Program}.cpp
FLAGS: -fopenmp

so:
rm -v *.o  # ensure OpenMp
FLAGS='-fopenmp' pikamake.sh drain/examples/Command-example.cpp

 */
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/prog/Command.h>
#include <drain/util/Test.h>

using namespace drain;

/// A command with a single parameter (string), see SimpleCommand.
struct EchoCmd : public SimpleCommand<std::string> {

	EchoCmd() : SimpleCommand<std::string>(__FUNCTION__, "Echoes something", "text", "none") {
	};

	void exec() const {
		std::cout << this->value << std::endl;
	}
};

/// A command with several parameters linked to member variables, see BasicCommand.
struct AddCmd : public BasicCommand {

	AddCmd() : BasicCommand(__FUNCTION__, "Imitates adding something") {
		getParameters().link("a", a = 1);
		getParameters().link("b", b = 2.5);
	};

	/// Copy constructor: the parameters must be re-linked to the members of the new object
	AddCmd(const AddCmd & cmd) : BasicCommand(cmd) {
		getParameters().copyStruct(cmd.getParameters(), cmd, *this);
	};

	int a;
	double b;

	mutable double result = 0.0;

	void exec() const {
		result = a + b;
		std::cout << getName() << ": " << a << " + " << b << " = " << result << std::endl;
	}
};

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Checks the command classes: names, parameters, assignments and copying.
/**
 *  Commands are the units of the command line interface of Rack; see also CommandBank-example.
 *  A command is stored in a bank and cloned each time it is executed, so copying must preserve the parameters.
 */
void run_tests(){

	// Single parameter command
	{
		EchoCmd cmd;
		const Command & c = cmd;
		DRAIN_TEST("simple: name", expectEqual, c.getName(), "EchoCmd");
		DRAIN_TEST("simple: description", expectEqual, c.getDescription(), "Echoes something");
		DRAIN_TEST("simple: parameters", expectEqual, str(c.getParameters()), "{text:\"none\"}");
		DRAIN_TEST("simple: initial value", expectEqual, cmd.value, "none");
		DRAIN_TEST("simple: has parameters", expectTrue, c.hasParameters());

		cmd.setParameters(std::string("hello"));
		DRAIN_TEST("simple: value from argument", expectEqual, cmd.value, "hello");
		DRAIN_TEST("simple: last parameters recorded", expectEqual, c.getLastParameters(), "hello");

		cmd.setParameters(std::string("text=bye"));
		DRAIN_TEST("simple: value from assignment", expectEqual, cmd.value, "bye");

		cmd.setParameters(std::string("with, comma"));
		DRAIN_TEST("simple: whole argument is the value", expectEqual, cmd.value, "with, comma");
	}

	// Several parameters
	{
		AddCmd cmd;
		const Command & c = cmd;
		DRAIN_TEST("basic: initial a", expectEqual, cmd.a, 1);
		DRAIN_TEST("basic: initial b", expectEqual, cmd.b, 2.5);
		DRAIN_TEST("basic: parameters", expectEqual, str(c.getParameters()), "{a:1,b:2.5}");

		cmd.setParameters(std::string("7,8.5"));
		DRAIN_TEST("basic: values by position, a", expectEqual, cmd.a, 7);
		DRAIN_TEST("basic: values by position, b", expectEqual, cmd.b, 8.5);
		DRAIN_TEST("basic: last parameters", expectEqual, c.getLastParameters(), "7,8.5");

		cmd.setParameters(std::string("b=3"));
		DRAIN_TEST("basic: named value, b", expectEqual, cmd.b, 3.0);
		DRAIN_TEST("basic: named value, a unchanged", expectEqual, cmd.a, 7);

		cmd.setParameter("a", 42);
		DRAIN_TEST("basic: setParameter", expectEqual, cmd.a, 42);

		// Executing uses the current values
		cmd.exec();
		DRAIN_TEST("basic: exec", expectEqual, cmd.result, 45.0);

		// Copy: values are copied, but the objects are independent
		AddCmd copy(cmd);
		DRAIN_TEST("copy: a", expectEqual, copy.a, 42);
		DRAIN_TEST("copy: b", expectEqual, copy.b, 3.0);
		DRAIN_TEST("copy: parameters", expectEqual, str(((const Command &)copy).getParameters()), "{a:42,b:3}");
		copy.a = 5;
		DRAIN_TEST("copy: modification does not affect the original", expectEqual, cmd.a, 42);
		copy.setParameters(std::string("a=6"));
		DRAIN_TEST("copy: parameters are linked to the copy", expectEqual, copy.a, 6);
		DRAIN_TEST("copy: original still unchanged", expectEqual, cmd.a, 42);
	}

	// Sections group the commands in help
	{
		AddCmd cmd;
		DRAIN_TEST("section: default", expectEqual, cmd.section, 0);
		cmd.section = 4;
		AddCmd copy(cmd);
		DRAIN_TEST("section: copied", expectEqual, copy.section, 4);
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << "Command classes demo. Usage:\n";
	std::cout << '\t' << argv[0] << " test\n";
	std::cout << '\t' << argv[0] << " [<a>,<b>]\n\n";

	AddCmd cmd;
	if (argc > 1){
		cmd.setParameters(std::string(argv[1]));
	}
	cmd.exec();

	EchoCmd echo;
	echo.exec();

	return 0;
}
