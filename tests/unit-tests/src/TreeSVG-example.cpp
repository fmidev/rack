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
 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Reference,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,Output,StyleXML,XML,TreeXML}.cpp
 REQUIRE: drain/image/{Alignment,AlignSVG,AlignAnchorSVG,MouseXML,SVG,TransformSVG,TreeSVG}.cpp

g ++ -I. drain/examples/TreeSVG-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,RegExp,StringTools,TreeXML}.cpp   drain/image/TreeSVG.cpp  -o TreeSVG-example
 */
#include <iostream>
#include <cassert>

#define VT100
#include <drain/Log.h>

#include <drain/Type.h>
#include <drain/util/Output.h>
#include <drain/util/TreeXML.h>
#include <drain/image/TreeSVG.h>
#include <drain/image/MouseXML.h>
#include <drain/image/MouseEventXML.h>
#include <drain/util/Test.h>
#include <sstream>
#include <cstring>


namespace drain {


/*
template <> // for T (Tree class)
template <> // for K (path elem arg)
inline
image::TreeSVG & image::TreeSVG::operator[](const int &x){
	return (*this)["reijo"];
}

template <> // for T (Tree class)
template <> // for K (path elem arg)
inline
const image::TreeSVG & image::TreeSVG::operator[](const int &x) const {
	return (*this)["reijo"];
}
*/

}


using namespace std;



using namespace drain;
using namespace drain::image;


/**
 *   See also: @Command
 */
template <class T>
class Parameter {

public:

	inline
	Parameter(){}

	inline
	Parameter<T> & setUnit(const std::string & s){
		unit = s;
		return *this;
	};

	/*  Consider:
	virtual
	const std::string & getName() const = 0;

	virtual
	const std::string & getDescription() const = 0;
	*/

	inline
	const std::string & getUnit(){
		return unit;
	};

protected:

	std::string unit;

};


/*
void fct(drain::image::NodeSVG & node, const std::initializer_list<Variable::init_pair_t > &l){

	drain::FlexVariableMap m;
	drain::SmartMapTools::setValues(m, l);
	std::cout << m  << '\n';

	node.set(l);
}
*/




/// Renders a node (and its subtree) to string.
std::string render(const TreeSVG & tree){
	std::stringstream sstr;
	NodeSVG::toStream(sstr, tree);
	return sstr.str();
}

void run_tests(){

	using drain::Test;

	// Node types
	{
		TreeSVG svg(svg::SVG);
		DRAIN_TEST("SVG: typeIs(SVG)", expectTrue, svg->typeIs(svg::SVG));
		DRAIN_TEST("SVG: not RECT", expectFalse, svg->typeIs(svg::RECT));
		DRAIN_TEST("SVG: tag name", expectEqual, svg->getTag(), "svg");

		TreeSVG & rect = svg.addChild(svg::RECT);
		DRAIN_TEST("RECT: typeIs(RECT)", expectTrue, rect->typeIs(svg::RECT));
		DRAIN_TEST("RECT: tag name", expectEqual, rect->getTag(), "rect");
		DRAIN_TEST("child count", expectEqual, (int)svg.getChildren().size(), 1);

		TreeSVG & circle = svg.addChild(svg::CIRCLE);
		DRAIN_TEST("CIRCLE: tag name", expectEqual, circle->getTag(), "circle");
		DRAIN_TEST("child count 2", expectEqual, (int)svg.getChildren().size(), 2);
	}

	// Geometry
	{
		TreeSVG svg(svg::SVG);
		svg->setGeometry(320, 200);
		DRAIN_TEST("geometry width",  expectEqual, (int)svg->getWidth(), 320);
		DRAIN_TEST("geometry height", expectEqual, (int)svg->getHeight(), 200);
		svg->setWidth(640);
		DRAIN_TEST("setWidth", expectEqual, (int)svg->getWidth(), 640);
		DRAIN_TEST("height unchanged", expectEqual, (int)svg->getHeight(), 200);
		svg->setHeight(100);
		DRAIN_TEST("setHeight", expectEqual, (int)svg->getHeight(), 100);

		TreeSVG & rect = svg.addChild(svg::RECT);
		rect->setGeometry(svg->getGeometry());
		DRAIN_TEST("child inherits width",  expectEqual, (int)rect->getWidth(), 640);
		DRAIN_TEST("child inherits height", expectEqual, (int)rect->getHeight(), 100);
	}

	// Attributes
	{
		TreeSVG svg(svg::SVG);
		svg->setAttribute("foo", "bar");
		DRAIN_TEST("string attribute", expectEqual, svg->getAttribute("foo", std::string()), "bar");
		svg->setAttribute("n", 7);
		DRAIN_TEST("int attribute", expectEqual, svg->getAttribute("n", 0), 7);
		DRAIN_TEST("hasAttribute", expectTrue, svg->hasAttribute("n"));
		svg->removeAttribute("n");
		DRAIN_TEST("removed attribute", expectFalse, svg->hasAttribute("n"));
	}

	// Output
	{
		TreeSVG svg(svg::SVG);
		svg->setGeometry(10, 20);
		const std::string s = render(svg);
		DRAIN_TEST("output starts with <svg", expectEqual, s.substr(0, 4), "<svg");
		DRAIN_TEST("output has height", expectTrue, s.find("height=\"20\"") != std::string::npos);
		DRAIN_TEST("output has width",  expectTrue, s.find("width=\"10\"")  != std::string::npos);
		DRAIN_TEST("output has namespace", expectTrue, s.find("xmlns=\"http://www.w3.org/2000/svg\"") != std::string::npos);

		svg.addChild(svg::RECT);
		DRAIN_TEST("output has rect", expectTrue, render(svg).find("<rect") != std::string::npos);
		DRAIN_TEST("output ends with </svg>", expectEqual, render(svg).substr(render(svg).size()-7), "</svg>\n");
	}

	// Mouse events
	{
		TreeSVG svg(svg::SVG);
		TreeSVG & rect = svg.addChild(svg::RECT);
		MouseEventXML<NodeSVG> mouseMove(svg, MouseXML::EventClass::MOVE, "superListener");
		mouseMove.setListenerNEW(rect);
		mouseMove.getListenerRoutine();
		const std::string s = render(svg);
		DRAIN_TEST("script element created", expectTrue, s.find("<script>") != std::string::npos);
		DRAIN_TEST("listener function", expectTrue, s.find("function handleMouseMove(evt)") != std::string::npos);
		DRAIN_TEST("listener attached to rect", expectTrue, s.find("onmousemove=\"handleMouseMove(evt)\"") != std::string::npos);
	}
}

int main(int argc, char **argv){

	drain::Logger mout(__FILE__, __FUNCTION__);
	drain::getLog().setVerbosity(LOG_INFO);

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		run_tests();
		return 0;
	}

	mout.note(drain::TypeName<NodeSVG>::str(), " demo");
	// std::cout << drain::TypeName<NodeSVG>::str() << '/' << drain::TypeName<NodeSVG>::str() << " demo \n";

	/*
	if (argc==1){
		cerr << "Usage:   " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ..." << endl;
		cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}
	*/

	TreeSVG svg(svg::SVG);
	// mout.attention("arg", (int)svg::SVG, " -> type: ", svg->getType());
	assert(svg->typeIs(svg::SVG));
	svg->setGeometry(320, 200);
	svg->setWidth(640); // svg->setWidth("640"); // Future option
	svg->setHeight(200);
	svg.data = {
			{"width", "800"},
			{"height", 600},
	};

	/*
	TreeSVG & hieno = drain::UtilsXML::ensureJavaScriptFunction(svg, "onMouseHieno", "ev", "elem");
	// hieno["eka"]    = " "; // window.mika = ev; // EKA";
	hieno["toka"]   = "console.info(ev);";
	hieno["kolkka"] = "console.info('mika');";
	hieno["vika"]->setComment("Lauto-naama");
	// hieno->ctext="Koe";
	// hieno.data.nodeToStream(cout);
	// NodeSVG::toStream(cout, hieno);
	NodeSVG::toStream(cout, svg);
	*/

	TreeSVG & rect = svg.addChild(svg::RECT);
	rect->setGeometry(svg->getGeometry());
	assert(rect->typeIs(svg::RECT));

	MouseEventXML<NodeSVG> mouseMove(svg, MouseXML::EventClass::MOVE, "superListener");

	mouseMove.setListenerNEW(rect);
	// TreeSVG & fct =
	mouseMove.getListenerRoutine();

	//TreeSVG & fct = MouseXML2<NodeSVG>::ensureMouseListener(MouseXML::addMouseListener(svg, rect, MouseXML::EventClass::MOVE);

	//fct.addChild() = "console.info(evt)";
	// fct.addChild() = "console.info(`${x},${y}`)";
	// std::cout << sprinter(svg).str();
	// TreeSVG & fct = MouseXML2<NodeSVG>;

	Output output("test.svg");
	NodeSVG::docToStream(output, svg);

	NodeSVG::toStream(cout, svg);

	return 0;

	// TreeSVG & grp = svg[svg::GROUP](svg::GROUP);
	//TreeSVG & dummy = svg.operator[]("dummy");
	TreeSVG superDummy;
	TreeSVG dummy(superDummy);
	cout << "dummy: " << dummy->getTag() << ' ' << dummy->getType() << '\n';

	NodeSVG::toStream(cout, dummy);

	/// Notice reference – should be always used when creating new child elements.
	/*
	TreeSVG & script1 = svg.addChild()(svg::SCRIPT);
	assert( script1->typeIs(svg::SCRIPT));
	assert(!script1->typeIs(svg::SVG));
	script1 = "function myFunct(console.log('Hello!'));";
	*/

	/// Defining style. Please check this!
	TreeSVG & styleGroup = svg["STYLE"](svg::STYLE);
	/// Group, if defined as STYLE, can be assigned CSS selectors directly as follows:
	styleGroup = {
			{"RECT",       "line:2px"},
			{"CIRCLE",     "color:  green; dulor: mega;  repass: false;"},
			{"#someId",    "stroke:2px"},
			{".someClass", "line:3px"},
	};
	assert(styleGroup["RECT"]->typeIs(svg::STYLE_SELECT));

	// Ambiguous way (if type unset):
	styleGroup["CIRCLE"] = "fill:magenta 2px";

	// Preferred way:
	styleGroup["CIRCLE"] = {{"line", "2px"}};
	styleGroup["CIRCLE"] = {{"color", "#ff00a0"}, {"text-anchor", "end"} };

	//

	// Not preferred way:
	styleGroup->setStyle("font-size:illegal; font-face:  nonsense;");
	styleGroup->set("line-size:illegal; line-style:  nonsense;");

	TreeSVG & group = svg["first"](svg::GROUP);
	group->set("data:name", "mainGroup");
	group->setStyle("fill", "red 2px");
	group->setStyle("scale", 0.5);
	group->setStyle("opacity", 0.33);

	/// Test: unnamed
	TreeSVG & elem = svg.addChild();
	assert(elem->isUndefined());
	elem->setType(svg::POLYGON);
	assert(elem->typeIs(svg::POLYGON));

	TreeSVG & circle = group.addChild()(svg::CIRCLE);
	circle->setStyle("stroke-dasharray", {1234, 4568});

	//circle->getStyle().at("stroke-dasharray");
	mout.attention(circle->getStyle().get("stroke-dasharray", "fail"));


	/*
	= {
			{"width", 100},
			{"height", 200}
	};
	*/
	//svg->set("width", 100);
	//svg->set("height", 200);

	// svg = {{"height", 333}, {"width", "444"}, {"BIMBO", true}};  (under construction... template problems)


	//group["r"]

	group["r"](svg::RECT) = "Dependent ctext.";
	group["r"]->set("width", 10);
	group["r"]->set("height", 20);

	group["t"](svg::TEXT) = "Explanation... free ctext.";
	//group["t"]->set("style", "fill:lightgreen");
	//group["t"]->ctext = "Explanation";
	group["t"]->set("x ", 15);
	group["t"]->set("y", 25);


	group["t"]->set("depth", 30); // FLEXIBLE
	// cout << "Starter" << std::endl;

	/// Path test
	/*
	TreeSVG::path_t p("koe/test/sika");
	svg(p);
	svg("toka/poka/joka");
	*/

	/// Elem init test
	// TODO: two-way dict "g" <-> "GROUP"
	for (auto type: {svg::GROUP, svg::CIRCLE, svg::IMAGE, svg::RECT}){
		TreeSVG & child = group[type](type);
		// TreeSVG & child = group.addChild()(type);
		child -> setId(NodeSVG::getTag(type),'/', type);
	}

	drain::TreeUtils::dump(svg);
	cout << '\n';

	NodeSVG::docToStream(cout, svg);

	cout << svg;
	cout << '\n';

	/*
	TreeSVG svg2;
	svg->set("test", "test1");
	svg2 = svg;
	cout << "Copy" << std::endl;
	cout << svg2;
	svg2->set("test", "test2");
	cout << svg;
	//svg.d
	*/
	return 0;
}
