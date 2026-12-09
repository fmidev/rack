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
 REQUIRE: drain/util/{FileInfo,StyleXML,XML,TreeXML}.cpp
 REQUIRE: drain/image/TreeXML-GDAL.cpp

 g+ + -I. drain/examples/TreeHTML-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,StringTools,TreeXML,RegExp}.cpp    -o TreeHTML-example
 */
#include <iostream>

#include <drain/Log.h>
#include <drain/Type.h>
#include <drain/util/TreeUtils.h>
#include <drain/image/TreeXML-GDAL.h>
#include <drain/util/Test.h>
#include <sstream>
#include <cstring>


/*
 <GDALMetadata >
  <Item name="SCALE" sample="0" role="scale" >0.4</Item>
  <Item name="OFFSET" sample="0" role="offset" >-36</Item>
  <Item name="IMAGETYPE" >Weather Radar,fiuta</Item>
  <Item name="TITLE" >PPI:</Item>
  <Item name="UNITS" >TH</Item>
</GDALMetadata>
 */

#include <drain/Enum.h>

/*
template <>
const drain::Enum<drain::image::GDAL::tag_t>::dict_t drain::Enum<drain::image::GDAL::tag_t>::dict = {
		{"ROOT", drain::image::GDAL::ROOT},
		{"USER", drain::image::GDAL::USER}
};
*/

/*
class MyClassList : public drain::ClassListXML {
public:
	template <typename E>
	inline  // drain::EnumFlagger<
	void add2(const E & arg) {
		insert(drain::Enum<E>::dict.getKey(arg));
	};
}
*/


enum Luokko {EKA=1, TOKA=2};

template <>
const drain::Enum<Luokko>::dict_t  drain::Enum<Luokko>::dict = {
		{"EKA",  Luokko::EKA},
		{"TOKA", Luokko::TOKA}
};

template <typename E>
struct EnumWraponen  {

	EnumWraponen(const E & value)  : value(value){};

	const E value;

	const std::string & str() const {
		return drain::Enum<E>::dict.getKey(value);
	}
};



/// Renders a tree to string.
std::string render(const drain::image::TreeGDAL & tree){
	std::stringstream sstr;
	sstr << tree;
	return sstr.str();
}

/// Note: XML syntax checking ("linting") of complete files is done in cli-tests (xmllint), not here.
void run_tests(){

	using drain::Test;
	typedef drain::image::GDAL GDAL;

	// Types and tags
	{
		drain::image::TreeGDAL gdal(GDAL::ROOT);
		DRAIN_TEST("root: typeIs(ROOT)", expectTrue, gdal->typeIs(GDAL::ROOT));
		DRAIN_TEST("root: tag", expectEqual, gdal->getTag(), "GDALMetadata");

		drain::image::TreeGDAL & item = gdal(std::string("a"))(GDAL::ITEM);
		DRAIN_TEST("item: typeIs(ITEM)", expectTrue, item->typeIs(GDAL::ITEM));
		DRAIN_TEST("item: tag", expectEqual, item->getTag(), "Item");
		DRAIN_TEST("item: child count", expectEqual, (int)gdal.getChildren().size(), 1);
	}

	// Empty root
	{
		drain::image::TreeGDAL gdal(GDAL::ROOT);
		DRAIN_TEST("empty root", expectEqual, render(gdal), "<GDALMetadata/>\n");
	}

	// Items with text and attributes
	{
		drain::image::TreeGDAL gdal(GDAL::ROOT);
		gdal["first"] = 12.345;
		gdal(std::string("second"))(GDAL::ITEM) = 34.5;
		gdal(std::string("3rd"))(GDAL::ITEM) = "meters";
		gdal["3rd"]->set("NAME", "units");

		DRAIN_TEST("items: child count", expectEqual, (int)gdal.getChildren().size(), 3);
		DRAIN_TEST("items: text of first", expectEqual, gdal["first"]->getText(), "12.345");
		DRAIN_TEST("items: text of second", expectEqual, gdal["second"]->getText(), "34.5");
		DRAIN_TEST("items: attribute NAME", expectEqual, gdal["3rd"]->getAttribute("NAME", std::string()), "units");
		DRAIN_TEST("items: output", expectEqual, render(gdal),
				"<GDALMetadata>\n"
				"  <Item>12.345</Item>\n"
				"  <Item>34.5</Item>\n"
				"  <Item NAME=\"units\">meters</Item>\n"
				"</GDALMetadata>\n");
	}

	// Style attribute must be separated from the tag name (regression: "<GDALMetadatastyle=...")
	{
		drain::image::TreeGDAL gdal(GDAL::ROOT);
		gdal->setStyle("stroke", "red");
		DRAIN_TEST("style only: no attributes", expectEqual, render(gdal), "<GDALMetadata style=\"stroke:red\"/>\n");

		gdal->set("NAME", "x");
		DRAIN_TEST("style after an attribute", expectEqual, render(gdal), "<GDALMetadata NAME=\"x\" style=\"stroke:red\"/>\n");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	// std::cout << drain::TypeName<T>::str() << '/' << drain::TypeName<T>::str() << " demo \n";
	std::cout << drain::TypeName<drain::image::TreeGDAL>::str() << " demo \n";
	std::cout << "Tag enum type: " << drain::TypeName<drain::image::NodeGDAL>::str() << '\n';


	/*
	if (argc==1){
		cerr << "Usage:   " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ..." << endl;
		cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}
	*/

	/*
	drain::ClassListXML list;
	list.add("A", "B", "C");
	list.add("Test");
	list.add(drain::image::GDAL::ROOT);
	list.add(drain::image::GDAL::USER);
	std::cerr << list << '\n';
	*/

	drain::image::TreeGDAL gdal(drain::image::GDAL::ROOT);
	gdal["first"] = 12.345;
	gdal(std::string("second"))(drain::image::GDAL::ITEM) = 34.5;
	gdal(std::string("3rd"))(drain::image::GDAL::ITEM) = "meters";
	gdal["3rd"]->set("NAME", "units");
	/*
	drain::image::TreeGDAL & sub = gdal["first"];
	sub("John") = 123.455;
	drain::image::TreeGDAL & sub2 = gdal("second");
	sub2("Jane") = true;
	*/
	//
	gdal->setStyle("stroke-testarray", {65, 78, 0});
	gdal->setStyle("stroke-dasharray", {1234, 4568});

	drain::TreeUtils::dump(gdal);

	std::cout << gdal;


	return 0;
}
