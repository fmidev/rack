/*

MIT License

Copyright (c) 2017 FMI Open Development / Markus Peura, first.last@fmi.fi

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

 */
/*
Part of Rack development has been done in the BALTRAD projects part-financed
by the European Union (European Regional Development Fund and European
Neighbourhood Partnership Instrument, Baltic Sea Region Programme 2007-2013)
 */

/*  // ,VariableLike

  REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,Reference,Sprinter,StringTools,RegExp,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
  REQUIRE: drain/util/{FileInfo,Output,StyleXML,Time,TreeXML,TreeHTML,XML}.cpp

  g+ + -I. drain/examples/Time-example.cpp drain/util/Time.cpp -o Time-example
 */

#include <stdlib.h>
#include <iostream>
#include <cassert>

#include <drain/Log.h>
#include <drain/Reference.h>
#include <drain/Variable.h>
#include <drain/FlexibleVariable.h>
// #include <drain/VariableAssign.h>

#include <drain/util/TreeHTML.h>
#include <drain/util/Output.h>


template <class T, class C>
void checkType(drain::Logger & mout, const C & c){

	static const std::type_info & t = typeid(T);
	static const std::string & tName = drain::Type::call<drain::simpleName>(t);

	const std::type_info & ct = c.getType();
	const std::string & ctName = drain::Type::call<drain::simpleName>(ct);

	if (ct == t){
		mout.accept(tName, " => ", ctName);
	}
	else if (c.isString()){
		mout.pending(tName, " => ", ctName);
	}
	else {
		mout.reject(tName, " => ", ctName);
	}

}


// Protected
inline
drain::TreeHTML & addTableRow(drain::TreeHTML & tableElem, drain::TreeHTML & tr, const std::string value = ""){

	for (const auto & entry: tableElem.getChildren()){
		// Using keys of the first row, create a new row. Often, it is the title row (TH elements).
		for (const auto & e: entry.second.getChildren()){
			tr[e.first]->setType(drain::Html::TD);
			tr[e.first] = value;
		}
		// Return after investigating the first row:
		return tr;
	}

	// If table is empty, also tr is.
	return tr;

}

inline
drain::TreeHTML & addTableRow(drain::TreeHTML & tableElem, const std::string & key = ""){

	// drain::TreeHTML & tr = drain::TreeUtilsHTML::addChild(tableElem,drain::Html::TR, key);
	drain::TreeHTML & tr = tableElem.addChild(key)(drain::Html::TR);

	return addTableRow(tableElem, tr);

}


std::string getValue(drain::Castable &c){
	if (c.isCharArrayString()){
		return drain::StringBuilder<>("'", c, "'");
	}
	else if (c.isString()){
		return drain::StringBuilder<>('"', c, '"');
	}
	else
		return c;
}

void addRow(drain::TreeHTML & table, const std::string & init, const std::string & expr, const std::string & key, const std::string & value){

	//drain::TreeHTML & tr = addTableRow(table, init+'_'+expr);
	drain::TreeHTML & tr = table[init+'_'+expr](drain::Html::TR);

	if (!tr.hasChildren()){
		 addTableRow(table, tr, "×"); // rename copy/init
	}

	tr["init"] = init;
	tr["expr"] = expr;
	tr[key] = value;
}

//#define DEMO_C1(init, expr, html) do { init; expr; appendHTML(html, drain::Html::TD, #init, #expr, getValue(variable), (variable.isLinking()?"reference":"") ); } while (0)

//#define DEMO_C1(init, expr, html) do { init; expr; drain::TreeUtilsHTML::appendElem(drain::TreeUtilsHTML::addChild(html,drain::Html::TR), drain::Html::TD, #init, #expr, getValue(variable), (variable.isLinking()?"reference":"") ); } while (0)
#define DEMO_C1(clsName, init, expr, html) do { init; expr; addRow(html, #init, #expr, clsName, getValue(variable) + (variable.isLinking()?"(ref)":"")); } while (0)


template <class V>
drain::TreeHTML & createHtmlTable(drain::TreeHTML & body, const std::string & label, const std::list<std::string> & states){ // "var", "ref", no whitespace.

	const std::string & clsName = drain::TypeName<V>::str();

	drain::TreeHTML & header = body[clsName+"-"+label+"-ctor"](drain::Html::H2);
	header = clsName+" constructors";

	drain::TreeHTML & table = body[clsName+"-"+label+"-table"](drain::Html::TABLE);

	drain::TreeHTML & tr    = table["data"](drain::Html::TR);
	//drain::TreeUtilsHTML::appendElem(tr, drain::Html::TH, "Context", "Constructor", "Final value");
	drain::TreeHTML & th1 = tr["init"](drain::Html::TH);
	th1 = "Context";

	drain::TreeHTML & th2 = tr["expr"](drain::Html::TH);
	th2 = "Constructor";

	for (const auto & s: states){
		drain::TreeHTML & th = tr[s](drain::Html::TH);
		th = s;
	}

	return table;
}



template <class V>
void demoVariableConstructors(drain::TreeHTML & table){

	const std::string & clsName = drain::TypeName<V>::str();

	DEMO_C1(clsName, , V variable;,                 table);
	DEMO_C1(clsName, , V variable(typeid(bool));,   table);
	DEMO_C1(clsName, , V variable(typeid(char));,   table);
	DEMO_C1(clsName, , V variable(typeid(int));,    table);
	DEMO_C1(clsName, , V variable(typeid(double));, table);
	DEMO_C1(clsName, , V variable('X');,            table);
	DEMO_C1(clsName, , V variable(false);,          table);
	DEMO_C1(clsName, , V variable(12345);,          table);
	DEMO_C1(clsName, , V variable(56.789);,         table);
	DEMO_C1(clsName, , V variable("Hello!");,       table);
	DEMO_C1(clsName, , V variable(std::string("Test"));,      table);

	DEMO_C1(clsName, const bool b=true;, V variable(b);,   table);
	DEMO_C1(clsName, const char c='Y';,  V variable(c);,   table);
	DEMO_C1(clsName, const int i=123;,   V variable(i);,   table);
	DEMO_C1(clsName, const double d=45.678;, V variable(d);,           table);
	DEMO_C1(clsName, const std::string str("Test");, V variable(str);, table);
	DEMO_C1(clsName, const char *s="123abc";, V variable(s);,    table);

	DEMO_C1(clsName, bool b=true;, V variable(b);,   table);
	DEMO_C1(clsName, char c='Y';,  V variable(c);,   table);
	DEMO_C1(clsName, int i=123;,   V variable(i);,   table);
	DEMO_C1(clsName, double d=45.678;, V variable(d);,           table);
	// DEMO_C1(clsName, const char *s="123abc";, V variable(s);,    table);
	DEMO_C1(clsName, std::string str("Test");, V variable(str);, table);

	DEMO_C1(clsName, , V variable = true;,       table);
	DEMO_C1(clsName, , V variable = 'Z';,        table);
	DEMO_C1(clsName, , V variable = 1234;,       table);
	DEMO_C1(clsName, , V variable = 345.67;,     table);
	DEMO_C1(clsName, , V variable = "12.34567";, table);

	DEMO_C1(clsName, V variable;, variable = true;,       table);
	DEMO_C1(clsName, V variable;, variable = 'Z';,        table);
	DEMO_C1(clsName, V variable;, variable = 1234;,       table);
	DEMO_C1(clsName, V variable;, variable = 345.67;,     table);
	DEMO_C1(clsName, V variable;, variable = "12.34567";, table);

}

template <class V>
void demoReferenceConstructors(drain::TreeHTML & table){

	const std::string & clsName = drain::TypeName<V>::str();

	DEMO_C1(clsName, , V variable;,                 table);
	DEMO_C1(clsName, bool b=true;, V variable(b);,   table);
	DEMO_C1(clsName, char c='Y';,  V variable(c);,   table);
	DEMO_C1(clsName, int i=123;,   V variable(i);,   table);
	DEMO_C1(clsName, double d=45.678;, V variable(d);,           table);
	DEMO_C1(clsName, std::string str("Test");, V variable(str);, table);

	// Assign!
	DEMO_C1(clsName, double d=45.678; V variable(d);, variable = "12.23";,           table);

	//DEMO_C1(V v(typeid(int)), td1, td2);

}



int main(int argc, char **argv){

	drain::getLog().setVerbosity(5);
	drain::Logger mout(__FILE__, __FUNCTION__);


	std::string empty;

	/// Fundamental tests - on which other tests rely as well.
	drain::Variable var;
	assert( var.isVariable());
	assert(!var.isLinkable());
	assert(!var.isLinking());


	drain::Reference ref;
	assert(!ref.isVariable());
	assert( ref.isLinkable());
	assert(!ref.isLinking()); // Not yet!

	drain::FlexibleVariable flex;
	assert( flex.isVariable());
	assert( flex.isLinkable());
	assert(!flex.isLinking());
	flex.link(empty);
	assert( flex.isLinking());
	flex.setType(typeid(float));

	var.reset();
	ref.reset();

	// Type::call<drain::typesetter>(*this, t);



	int x = 5;
	flex.link(x);
	//flex = 6;
	flex.info(std::cerr);
	std::cerr << '/' << x << std::endl;

	flex.setType(typeid(double));
	flex = 7;
	flex.info(std::cerr);
	std::cerr << '/' << x << std::endl;
	// flex.link(empty);
	// flex = "";



	if (argc <= 1){
		std::cout << "Demonstration of assigning values to and from Castables, Variables and Referencers.\n";
		std::cout << "Usage:\n   " << argv[0] << " <input1> <input2> ... ]\n";
		std::cout << "Example:\n " << argv[0] << " 123.45  456.789E+6 Åland ... ]\n\n";
		return 1;
	}

	drain::TreeHTML html;
	html(drain::Html::HTML);

	// html["head"](drain::Html::HEAD);
	drain::TreeHTML & head  = html[drain::Html::HEAD](drain::Html::HEAD);

	drain::TreeHTML & style = head[drain::Html::STYLE](drain::Html::STYLE);
	style["table, th, td"] = "color: blue; border: 1px solid;";
	style["table"] = "border-collapse: collapse;";
	style["td"] = "font-family: monospace;";
	/*
	style->set("table, th, td", "color: blue; border: 1px solid;");
	style->set("table", "border-collapse: collapse;");
	style->set("td", "font-family: monospace;");
	*/

	//style->setStyle("table", "block-size:1; entry-pentry:rgb(0,1,1)");
	//style->setStyle("div",  "color: blue; line-width: 20pix");

	//drain::TreeHTML & body = html["body"](drain::Html::BODY);
	drain::TreeHTML & body = html[drain::Html::BODY](drain::Html::BODY);

	drain::TreeHTML & h1 = body["main-header"](drain::Html::H1);
	h1 = "Variables: Reference, Variable and FlexibleVariable";

	{
		drain::TreeHTML & table = createHtmlTable<drain::Variable>(body, "var", {"Variable", "FlexibleVariable", "Reference"});
		demoVariableConstructors<drain::Variable>(table);
		demoVariableConstructors<drain::FlexibleVariable>(table);

		demoReferenceConstructors<drain::Reference>(table);

	}

	drain::TreeHTML & pre = body["remark"](drain::Html::PRE);
	pre.data.setText("Created by: ", __FILE__ );

	/*
	{
		drain::TreeHTML & table = createHtmlTable<drain::FlexibleVariable>(body, "flex",  {"Variable", "FlexibleVariable", "Reference"});
		demoVariableConstructors<drain::FlexibleVariable>(table);
		demoReferenceConstructors<drain::Reference>(table);
	}
	*/

	//drain::TreeHTML & table = createHtmlTable<V>(body, "ref", {"Variable", "Reference", "FlexibleVariable"});
	//demoReferenceConstructors<drain::Reference>(body);
	//demoReferenceConstructors<drain::FlexibleVariable>(body);


	for (int i=1; i<argc; ++i){

		const char *s = argv[i];
		std::cerr << "Arg " << i << ":\t" << s << '\n';

		std::string str = s;
		// UNUSED: int k = atoi(s);
		// UNUSED: double d = atof(s);

		/*
		if (d != 0){

			if (::rint(d) == k){
				std::cerr << "---INT---\n";
				demo<int>(str);
				demo<int>(k);
				demo<int>(d);
			}
			else {
				std::cerr << "---DBL---\n";
				demo<double>(str);
				demo<double>(k);
				demo<double>(d);
			}

		}

		// else {

		//std::cout << "Storage type: string\n";
		std::cout << "---STR---\n";
		demo<std::string>(str);


		//demo<std::string>(k);
		//demo<std::string>(d);

		if (false){
			// test len==1 ?
			std::cout << "---CHR---\n";
			demo<char>(str,0);
			demo<char>(k,0);
			demo<char>(d,0);

		}
		*/
	}

	//drain::FilePath outPath();
	// outPath.extension = "html";
	drain::Output outfile(std::string(argv[0]) + ".html");

	drain::NodeHTML::toStream(outfile, html);


	/*
	switch (argc){
	case 4:
		formatOut = argv[3];
		// no break
	case 3:
		formatIn = argv[2];
		// no break
	case 2:
		time.setTime(argv[1], formatIn);
		break;
	default:
		std::cerr << "Usage:\n  "   << argv[0] << " <time-string> [<format-in>]  [<format-out>]\n";
		std::cerr << "Example:\n  " << argv[0] << " '" << time.str(formatIn) << "' '" << formatIn << "' '" << formatOut << "'" << std::endl;
	}
	 */


	return 0;
}
