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
 REQUIRE: drain/util/{FileInfo,StyleXML,TreeHTML,TreeXML,XML}.cpp

 g+ + -I. drain/examples/TreeHTML-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,StringTools,TreeXML,RegExp}.cpp    -o TreeHTML-example
 */
#include <iostream>
#include <cassert>

#include <drain/Converter.h>
//#include <drain/Enum.h>

#include <drain/TypeName.h>
#include <drain/util/TreeHTML.h>
#include <drain/util/Test.h>
#include <sstream>
#include <cstring>

class TreeXMLvisitor {

public:

	static int count;


	// template <class T>
	int visitPrefix(const drain::TreeHTML & tree, const typename drain::TreeHTML::path_t & path){


		// Yes.
		const drain::TreeHTML & t = tree(path);
		std::cout << path << '('<< t->getId() << '|' << t->getNativeType() << ')' << ':'  << '\n'; // << tree(path).data

		for (const auto & attr: t.data.getMap()){
			std::cout << '\t' << attr.first << ':' << attr.second << '\n'; // << tree(path).data
		}
		if (!t->ctext.empty()){
			std::cout << '"' << t->ctext << '"' << '\n';
		}

		return 0;
	}

	// template <class T>
	int visitPostfix(const drain::TreeHTML & tree, const typename drain::TreeHTML::path_t & path) const {
		return 0;
	}

};

int TreeXMLvisitor::count(0);


DRAIN_TYPENAME(TreeXMLvisitor);

enum MyFields {
	NAME,
	ADDRESS,
	EMAIL
};

DRAIN_ENUM_DICT(MyFields) = {
	DRAIN_ENUM_ENTRY(MyFields, NAME),
	DRAIN_ENUM_ENTRY(MyFields, ADDRESS),
	DRAIN_ENUM_ENTRY(MyFields, EMAIL),
};

DRAIN_TYPENAME(MyFields);
DRAIN_ENUM_OSTREAM(MyFields);

// DRAIN_ENUM_CONV(MyFields);
namespace drain {

DRAIN_ENUM_CONV(MyFields);

/* OK with this
template <>
template <>
TreeHTML & TreeHTML::addChild(const MyFields & key){
	return TreeHTML::addChild(Enum<MyFields>::dict.getKey(key));
}
*/

template <>
template <>
const std::string & TreeHTML::getKey(const MyFields & f){
	return Enum<MyFields>::dict.getKey(f);
}


}  // namespace drain




/// Renders a document (with the DOCTYPE header) to string.
std::string renderDoc(const drain::TreeHTML & tree){
	std::stringstream sstr;
	drain::NodeHTML::docToStream(sstr, tree);
	return sstr.str();
}

/// Renders a subtree (without the DOCTYPE header) to string.
std::string render(const drain::TreeHTML & tree){
	std::stringstream sstr;
	drain::NodeHTML::toStream(sstr, tree);
	return sstr.str();
}

/// Note: XML/HTML syntax checking ("linting") of complete files is done in cli-tests (xmllint), not here.
void run_tests(){

	using drain::Test;
	typedef drain::NodeHTML NodeHTML;

	// Types and tags
	{
		drain::TreeHTML html;
		html(NodeHTML::HTML);
		DRAIN_TEST("html: type", expectTrue, html->typeIs(NodeHTML::HTML));
		DRAIN_TEST("html: tag", expectEqual, html->getTag(), "html");

		drain::TreeHTML & head = html[NodeHTML::HEAD](NodeHTML::HEAD);
		drain::TreeHTML & body = html[NodeHTML::BODY](NodeHTML::BODY);
		DRAIN_TEST("head: tag", expectEqual, head->getTag(), "head");
		DRAIN_TEST("body: tag", expectEqual, body->getTag(), "body");
		DRAIN_TEST("html: child count", expectEqual, (int)html.getChildren().size(), 2);

		DRAIN_TEST("document", expectEqual, renderDoc(html),
				"<!DOCTYPE html>\n"
				"<html>\n"
				"  <head></head>\n"
				"  <body></body>\n"
				"</html>\n");
	}

	// Default child types: children of a table are rows, children of a row are cells
	{
		drain::TreeHTML table(NodeHTML::TABLE);
		drain::TreeHTML & tr = table.addChild();
		DRAIN_TEST("table child: TR", expectTrue, tr->typeIs(NodeHTML::TR));
		drain::TreeHTML & td = tr.addChild();
		DRAIN_TEST("row child: TD", expectTrue, td->typeIs(NodeHTML::TD));
	}

	// Enum-keyed children, and text
	{
		drain::TreeHTML html(NodeHTML::HTML);
		for (const auto & entry: drain::Enum<MyFields>::dict){
			drain::TreeHTML & child = html.addChild(entry.second)(NodeHTML::LI);
			child->setText(entry.first, '-', html.getChildren().size());
		}
		DRAIN_TEST("list items: count", expectEqual, (int)html.getChildren().size(), 3);
		DRAIN_TEST("list item: text", expectEqual, html["NAME"]->getText(), "NAME-1");
		DRAIN_TEST("list items: output", expectEqual, render(html),
				"<html>\n"
				"  <li>NAME-1</li>\n"
				"  <li>ADDRESS-2</li>\n"
				"  <li>EMAIL-3</li>\n"
				"</html>\n");
	}

	// Attributes
	{
		drain::TreeHTML body(NodeHTML::BODY);
		body->set("name", "document");
		body->set("owner", "state");
		DRAIN_TEST("attribute", expectEqual, body->getAttribute("name", std::string()), "document");
		DRAIN_TEST("attributes: output", expectEqual, render(body), "<body name=\"document\" owner=\"state\"></body>\n");
	}

	// Singular elements: written as empty tags, without a closing tag
	{
		drain::TreeHTML br(NodeHTML::BR);
		DRAIN_TEST("br: singular", expectEqual, render(br), "<br/>\n");
		drain::TreeHTML hr(NodeHTML::HR);
		DRAIN_TEST("hr: singular", expectEqual, render(hr), "<hr/>\n");
		drain::TreeHTML meta(NodeHTML::META);
		meta->set("charset", "utf-8");
		DRAIN_TEST("meta: singular, with attribute", expectEqual, render(meta), "<meta charset=\"utf-8\"/>\n");
		drain::TreeHTML img(NodeHTML::IMG);
		img->set("src", "image_url");
		DRAIN_TEST("img: singular (HTML5 void element)", expectEqual, render(img), "<img src=\"image_url\"/>\n");
		drain::TreeHTML link(NodeHTML::LINK);
		link->set("rel", "stylesheet");
		DRAIN_TEST("link: singular (HTML5 void element)", expectEqual, render(link), "<link rel=\"stylesheet\"/>\n");
		drain::TreeHTML base(NodeHTML::BASE);
		base->set("href", "/");
		DRAIN_TEST("base: singular (HTML5 void element)", expectEqual, render(base), "<base href=\"/\"/>\n");
		drain::TreeHTML div(NodeHTML::DIV);
		DRAIN_TEST("div: not singular", expectEqual, render(div), "<div></div>\n");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	//std::cout << drain::TypeName<T>::str() << '/' << drain::TypeName<T>::str() << " demo \n";
	std::cout << drain::TypeName<drain::TreeHTML>::str() << " demo \n";
	std::cout << "Tag enum type: " << drain::TypeName<drain::NodeHTML>::str() << '\n';

	std::cout << "visitor: " << drain::TypeName<TreeXMLvisitor>::str() << '\n';

	/* Keep for debugging
	for (const auto & entry: drain::Enum<drain::Html::tag_t>::dict){
		std::cout << entry.first << '\t' << entry.second << '\n';
	}
	*/
	/*
	if (argc==1){
		cerr << "Usage:   " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ..." << endl;
		cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}
	*/

	drain::TreeHTML html;
	html(drain::NodeHTML::HTML);
	assert(html->getType() == drain::NodeHTML::HTML);

	drain::TreeHTML & head = html[drain::NodeHTML::HEAD](drain::NodeHTML::HEAD);
	assert(head->getType() == drain::NodeHTML::HEAD);

	drain::TreeHTML & body = html[drain::NodeHTML::BODY](drain::NodeHTML::BODY);
	assert(body->getType() == drain::NodeHTML::BODY);

	std::stringstream sstr;
	drain::NodeHTML::docToStream(sstr, html);
	std::cout << sstr.str() << '\n';
	assert(sstr.str() ==
			"<!DOCTYPE html>\n"
			"<html>\n"
			"  <head></head>\n"
			"  <body></body>\n"
			"</html>\n"
	);

	for (const auto & entry: drain::Enum<MyFields>::dict){
		std::cout << entry.first << ':' << entry.second << '\n';
		drain::TreeHTML & child = html.addChild(entry.second)(drain::NodeHTML::LI);
		child->setText(entry.first, '-', html.getChildren().size());
	}

	drain::NodeHTML::docToStream(std::cout, html);

	exit(0);





	drain::TreeHTML & style = drain::UtilsXML::getHeaderObject(html, drain::Html::STYLE);
	// assert: in head

	// drain::TreeHTML & style = head[drain::Html::STYLE](drain::Html::STYLE);
	style->setStyle("color:blue; line-width:20pix"); // handled wrong (error!)
	assert(style.empty());
	style[".koe"] = "stroke:none; fill:cyan";
	style[".koe"]->setStyle("span:color:blue; div:line-width:20pix"); // accepted but ugly way
	//style[".koe"]->setComment("skipped?");
	style[".koe"]->set("width", 212.0);

	// style[drain::NodeHTML::TABLE] = "block-size:1; entry-pentry:rgb(0,1,1)";
	// assert!
	// style->setStyle("table", "block-size:1; entry-pentry:rgb(0,1,1)");
	style[drain::NodeHTML::DIV] = "color: blue; line-width: 20pix";

	// Note: appending
	style[drain::NodeHTML::TABLE] = {
			{"color", "false-blue"},
			{"line-width", "20pix"},
	};
	// style->set("table", "color:  false-blue; line-width:  20pix"); // ambiguous -to be removed
	style[drain::NodeHTML::TABLE] = "color:  false-red; line-width: 10pix";
	// A good habit: TAG style defined through tags internal (enum) name
	style[drain::NodeHTML::IMG] = {{"color","false-red"}, {"line-width","10pix"}};


	/// Unique (unambiguous) elements can be addressed by tag type
	//  body(drain::NodeHTML::BODY);
	body->set("name", "document");
	body->set("owner", "state");
	body->set("style", "fill:red");
	body->set("style", "stroke:blue");
	body = {
			{"client", "external"},
			{"transparency", 0.76},
			{"public", true},
	};
	body->setStyle("opacity", 0.5);
	body->setStyle("transform:test; keijo:mäki");


	std::cout << "node output examples: \n";
	std::cout << body.data << '\n';
	drain::Sprinter::toStream(std::cout, body.data.getAttributes(), drain::Sprinter::jsonLayout);
	std::cout << '\n';
	drain::Sprinter::toStream(std::cout, body.data.getAttributes(), drain::Sprinter::pythonLayout);
	std::cout << '\n';
	//std::cout << "node output example: " << body.data << '\n';

	body["p"](drain::NodeHTML::P) = "Some text.";
	// Some compilers do like above (simultaneous type and text assignment).
	assert(body["p"]->getType() == drain::Html::P);
	body["p"]->set("style", "fill:red");

	body["logo"](drain::NodeHTML::IMG)->set("src", "image_url");

	drain::TreeHTML & table = body[drain::Html::TABLE](drain::Html::TABLE);
	drain::TreeHTML & tr = table.addChild();
	assert(tr->getType() == drain::Html::TR);
	// UNUSED: drain::TreeHTML & th = tr.addChild()(drain::Html::TH);
	drain::TreeHTML & td = tr.addChild(); //(drain::Html::TR);
	assert(td->getType() == drain::Html::TD);

	drain::TreeHTML & coolHead = table["HEAD"](drain::Html::HEAD);
	coolHead->setText("koe");

	html("body/rauno/käki/mäkinen")(drain::NodeHTML::DIV);
	//body.append("span");

	drain::TreeHTML dummy(drain::Html::TD);
	dummy = "×";
	html("body/rauno/käki/mäkinen") = dummy;

	TreeXMLvisitor handler;
	drain::TreeUtils::traverse(handler, html);

	drain::TreeUtils::dump(html);

	std::cout << html;

	// const drain::TreeHTML & htm = html;
	// drain::TreeUtils::traverse(handler, htm);


	return 0;
}
