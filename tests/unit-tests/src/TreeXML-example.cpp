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
// ,TreeUtils
 REQUIRE: drain/{Caster,Castable,Log,FlexibleVariable,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,StyleXML,TreeXML,XML}.cpp
 REQUIRE: drain/image/TreeXML-GDAL.cpp

 g+ + -I. drain/examples/TreeHTML-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,StringTools,TreeXML,RegExp}.cpp    -o TreeHTML-example
 */
#include <iostream>
#include <cassert>

#include <drain/Log.h>
#include <drain/Converter.h>
#include <drain/StringWrapper.h>
#include <drain/Enum.h>
#include <drain/util/TreeXML.h>
#include <drain/util/UtilsXML.h>
#include <drain/util/Test.h>
#include <sstream>
#include <cstring>

// #include <drain/image/TreeSVG.h>

/*
template <>
const drain::Enum<drain::image::GDAL::tag_t>::dict_t drain::Enum<drain::image::GDAL::tag_t>::dict = {
		{"ROOT", drain::image::GDAL::ROOT},
		{"USER", drain::image::GDAL::USER}
};
*/

// #define DRAIN_ENUM_DICT(name) drain::Enum<name>::dict_t drain::Enum<name>::dict

namespace drain {


template <>
inline
const std::string & NodeXML<int>::getTag() const {
	return drain::Enum<int,XML>::dict.getKey(this->type, false);
}


/** Derived classes typically use true enumeration types instead of int.
 *  This base class implementation is specific as xml_tag_t is \c int .
 *
 */
template <>
const std::string & TreeXML::node_data_t::getTag(const int & type){
	return drain::Enum<int,XML>::getDict().getKey(type, false);
}


/** Derived classes typically use Enum types.
 *
 *  Then DRAIN_XML_ENUM_KEY() macro is handy, but cannot be used in this case of a base class,
 *  where implementation is specific as xml_tag_t is \c int .
 */
template <> // for T (Tree class)
template <> // for K (path elem arg)
inline
const TreeXML::key_t & TreeXML::getKey(const int & i){
	return TreeXML::node_data_t::getTag(i); // const !
}

/// Set type simply with operator(type)
/**  Derived classes typically use Enum types, and this is handled by:
 *   DRAIN_XML_EASY_TYPE(TreeXML)
 */
template <>
template <>
inline
TreeXML & TreeXML::operator()(const TreeXML::node_data_t::xml_tag_t & type){
	return UtilsXML::setType(*this, type);
}
}

// DRAIN_XML_EASY_TYPE(drain::TreeXML);



/// Renders a tree to string (no console noise).
std::string render(const drain::TreeXML & tree){
	std::stringstream sstr;
	drain::TreeXML::node_data_t::toStream(sstr, tree);
	return sstr.str();
}

void run_tests(){

	using drain::Test;
	typedef drain::XML XML;

	// Base type constants
	DRAIN_TEST("XML::COMMENT value", expectEqual, (int)XML::COMMENT, 1);
	DRAIN_TEST("XML::CTEXT value",   expectEqual, (int)XML::CTEXT, 2);

	// Type handling
	{
		drain::TreeXML tree;
		DRAIN_TEST("new node is undefined", expectTrue, tree->isUndefined());

		tree->setType(XML::SCRIPT);
		DRAIN_TEST("after setType: not undefined", expectFalse, tree->isUndefined());
		DRAIN_TEST("typeIs(SCRIPT)", expectTrue, tree->typeIs(XML::SCRIPT));
		DRAIN_TEST("typeIs(COMMENT) false", expectFalse, tree->typeIs(XML::COMMENT));
		DRAIN_TEST("typeIs(COMMENT, SCRIPT) any-of", expectTrue, tree->typeIs(XML::COMMENT, XML::SCRIPT));
	}

	// Comment and text
	{
		drain::TreeXML tree;
		tree->setComment("hello");
		DRAIN_TEST("comment type", expectTrue, tree->isComment());
		DRAIN_TEST("comment text", expectEqual, tree->ctext, "hello");

		drain::TreeXML text;
		text->setText("plain");
		DRAIN_TEST("text type CTEXT", expectTrue, text->isCText());
		DRAIN_TEST("text content", expectEqual, text->ctext, "plain");

		drain::TreeXML multi;
		multi->setText("a", 1, 'b');
		DRAIN_TEST("variadic setText", expectEqual, multi->ctext, "a1b");

		// setTextSafe encodes '&', '<', '>' and spaces; encoding is done in one pass (no double encoding)
		drain::TreeXML safe;
		safe->setTextSafe("a<b>&c d");
		DRAIN_TEST("setTextSafe: entities", expectEqual, safe->ctext, "a&#60;b&#62;&#38;c&#160;d");
		safe->setTextSafe("R&D");
		DRAIN_TEST("setTextSafe: ampersand", expectEqual, safe->ctext, "R&#38;D");
		safe->setTextSafe("&amp;");
		DRAIN_TEST("setTextSafe: text is plain, entities in it are encoded", expectEqual, safe->ctext, "&#38;amp;");
		safe->setTextSafe("plain", 12, 'x');
		DRAIN_TEST("setTextSafe: variadic", expectEqual, safe->ctext, "plain12x");

		// setTextEscaped encodes only what XML requires: '&', '<', '>' ; spaces are kept
		drain::TreeXML escaped;
		escaped->setTextEscaped("a<b>&c d");
		DRAIN_TEST("setTextEscaped: entities, spaces kept", expectEqual, escaped->ctext, "a&#60;b&#62;&#38;c d");
		escaped->setTextEscaped("plain", 12, 'x');
		DRAIN_TEST("setTextEscaped: variadic", expectEqual, escaped->ctext, "plain12x");
	}

	// Identifiers
	{
		drain::TreeXML tree;
		tree->setType(XML::SCRIPT);
		tree->setId("myId");
		DRAIN_TEST("getId", expectEqual, tree->getId(), "myId");
	}

	// Attributes
	{
		drain::TreeXML tree;
		tree->setType(XML::SCRIPT);
		tree->setAttribute("a", "b");
		tree->setAttribute("n", 12);
		DRAIN_TEST("string attribute", expectEqual, tree->getAttribute("a", std::string()), "b");
		DRAIN_TEST("int attribute", expectEqual, tree->getAttribute("n", 0), 12);
		DRAIN_TEST("attribute absent: default", expectEqual, tree->getAttribute("none", std::string("dflt")), "dflt");
		tree->removeAttribute("a");
		DRAIN_TEST("removed attribute", expectEqual, tree->getAttribute("a", std::string("gone")), "gone");
	}

	// Children
	{
		drain::TreeXML tree;
		tree->setType(XML::SCRIPT);
		drain::TreeXML & c1 = tree["first"];
		c1->setComment("c");
		tree["second"]->setText("t");
		DRAIN_TEST("child count", expectEqual, (int)tree.getChildren().size(), 2);
		DRAIN_TEST("child exists", expectTrue, tree.hasChild("first"));
		DRAIN_TEST("child missing", expectFalse, tree.hasChild("third"));
	}

	// Output
	{
		drain::TreeXML tree;
		tree->setType(XML::SCRIPT);
		DRAIN_TEST("empty script output", expectEqual, render(tree), "<script></script>\n");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::TreeXML tree;

	//tree->setType(drain::XML::SCRIPT);

	tree[drain::XML::SCRIPT](drain::XML::SCRIPT);

	drain::TreeUtils::dump(tree, std::cout);

	drain::TreeXML::node_data_t::toStream(std::cout, tree);

	// std::cout << wrapper << std::endl;
	// assert(wrapper == "RECTANGLE");


	return 0;

}
