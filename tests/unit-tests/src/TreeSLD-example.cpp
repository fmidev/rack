/*

    Copyright 2001 - 2025  Markus Peura, Finnish Meteorological Institute (First.Last@fmi.fi)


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
 Styled Layer Descriptor (SLD) trees, as used for managing image styles in GeoServer.

 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Reference,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,StyleXML,TreeXML,XML}.cpp
 REQUIRE: drain/image/TreeSLD.cpp

 Note: syntax checking ("linting") and schema validation of complete SLD files belong to cli-tests, not here.
 */
#include <iostream>
#include <sstream>
#include <cstring>

#include <drain/Log.h>
#include <drain/Type.h>
#include <drain/util/Test.h>
#include <drain/image/TreeSLD.h>

using drain::image::SLD;
using drain::image::TreeSLD;
using drain::image::NodeSLD;


/// Renders a subtree (without the XML header) to string.
std::string render(const TreeSLD & tree){
	std::stringstream sstr;
	NodeSLD::toStream(sstr, tree);
	return sstr.str();
}

/// Renders a document (with the XML header) to string.
std::string renderDoc(const TreeSLD & tree){
	std::stringstream sstr;
	NodeSLD::docToStream(sstr, tree);
	return sstr.str();
}

/// Builds the skeleton of a GeoServer style: layer, user style, and a color map of a raster symbolizer.
TreeSLD & createStyleSkeleton(TreeSLD & sld, const std::string & name){

	sld->setType(SLD::StyledLayerDescriptor);

	TreeSLD & namedLayer = sld[SLD::NamedLayer](SLD::NamedLayer);
	namedLayer[SLD::Name](SLD::Name) = name;

	TreeSLD & userStyle = namedLayer[SLD::UserStyle](SLD::UserStyle);
	userStyle[SLD::Name](SLD::Name) = name;
	userStyle[SLD::Title](SLD::Title) = "Title of " + name;

	TreeSLD & rule = userStyle[SLD::FeatureTypeStyle](SLD::FeatureTypeStyle)[SLD::Rule](SLD::Rule);
	TreeSLD & raster = rule[SLD::RasterSymbolizer](SLD::RasterSymbolizer);
	raster[SLD::Opacity](SLD::Opacity) = "1.0";
	return raster[SLD::ColorMap](SLD::ColorMap);
}


void run_tests(){

	using drain::Test;

	// Types and tag names
	{
		TreeSLD undefined;
		DRAIN_TEST("default node: undefined", expectTrue, undefined->isUndefined());

		const std::pair<SLD::tag_t,const char *> tags[] = {
				{SLD::StyledLayerDescriptor, "StyledLayerDescriptor"},
				{SLD::NamedLayer,        "NamedLayer"},
				{SLD::UserStyle,         "UserStyle"},
				{SLD::Name,              "Name"},
				{SLD::Title,             "Title"},
				{SLD::Abstract,          "Abstract"},
				{SLD::FeatureTypeStyle,  "FeatureTypeStyle"},
				{SLD::Rule,              "Rule"},
				{SLD::RasterSymbolizer,  "RasterSymbolizer"},
				{SLD::Opacity,           "Opacity"},
				{SLD::ColorMap,          "ColorMap"},
				{SLD::ColorMapEntry,     "ColorMapEntry"},
		};
		for (const auto & entry: tags){
			TreeSLD node(entry.first);
			DRAIN_TEST(std::string("tag of ") + entry.second, expectEqual, node->getTag(), entry.second);
			DRAIN_TEST(std::string("typeIs ") + entry.second, expectTrue, node->typeIs(entry.first));
		}
	}

	// The root element has the standard attributes of GeoServer SLD
	{
		TreeSLD sld(SLD::StyledLayerDescriptor);
		DRAIN_TEST("root: version", expectEqual, sld->getAttribute("version", std::string()), "1.0.0");
		DRAIN_TEST("root: xmlns", expectEqual, sld->getAttribute("xmlns", std::string()), "http://www.opengis.net/sld");
		DRAIN_TEST("root: xmlns:ogc", expectEqual, sld->getAttribute("xmlns:ogc", std::string()), "http://www.opengis.net/ogc");
		DRAIN_TEST("root: xmlns:xlink", expectEqual, sld->getAttribute("xmlns:xlink", std::string()), "http://www.w3.org/1999/xlink");
		DRAIN_TEST("root: xmlns:xsi", expectEqual, sld->getAttribute("xmlns:xsi", std::string()), "http://www.w3.org/2001/XMLSchema-instance");
		DRAIN_TEST("root: schema location", expectTrue, sld->hasAttribute("xsi:schemaLocation"));

		const std::string s = render(sld);
		DRAIN_TEST("root: empty element", expectEqual, s.substr(0, 22), "<StyledLayerDescriptor");
		DRAIN_TEST("root: empty element is self-closed", expectEqual, s.substr(s.size()-3), "/>\n");

		// XML header of a document
		const std::string doc = renderDoc(sld);
		DRAIN_TEST("document: XML header", expectEqual, doc.substr(0, 6), "<?xml ");
		DRAIN_TEST("document: XML version",  expectTrue, doc.find("version=\"1.0\"") != std::string::npos);
		DRAIN_TEST("document: XML encoding", expectTrue, doc.find("encoding=\"UTF-8\"") != std::string::npos);
		DRAIN_TEST("document: root after header", expectTrue, doc.find("?>\n<StyledLayerDescriptor") != std::string::npos);
	}

	// Elements with text
	{
		TreeSLD name(SLD::Name);
		name = "my_style";
		DRAIN_TEST("text element", expectEqual, render(name), "<Name>my_style</Name>\n");

		TreeSLD title(SLD::Title);
		// setTextSafe() encodes '<', '>' and spaces (as non-breaking spaces).
		// Note: '&' is not encoded (see XML::getCTextConversionMap()), so it must not appear in the text.
		title->setTextSafe("Rain snow<5");
		DRAIN_TEST("text element: setTextSafe", expectEqual, render(title), "<Title>Rain&#160;snow&#60;5</Title>\n");

		TreeSLD comment(SLD::COMMENT);
		comment = "Remark";
		DRAIN_TEST("comment", expectEqual, render(comment), "<!-- Remark /-->\n");
	}

	// ColorMapEntry is a singular element: written as <ColorMapEntry .../>, and its colour is the text content
	{
		TreeSLD entry(SLD::ColorMapEntry);
		DRAIN_TEST("entry: singular", expectTrue, entry->isSingular());
		DRAIN_TEST("entry: empty", expectEqual, render(entry), "<ColorMapEntry/>\n");

		entry->ctext = "#ff8000";
		DRAIN_TEST("entry: text is the 'color' attribute", expectEqual, entry->getAttribute("color", std::string()), "#ff8000");
		entry->set("quantity", 12.5);
		entry->set("label", "orange");
		entry->set("opacity", 0.5);
		DRAIN_TEST("entry: attributes", expectEqual, render(entry),
				"<ColorMapEntry color=\"#ff8000\" label=\"orange\" opacity=\"0.5\" quantity=\"12.5\"/>\n");

		TreeSLD name(SLD::Name);
		DRAIN_TEST("name: not singular", expectFalse, name->isSingular());
	}

	// A complete GeoServer style
	{
		TreeSLD sld;
		TreeSLD & colorMap = createStyleSkeleton(sld, "my_style");
		colorMap->set("type", "intervals");

		const char * colors[] = {"#000000", "#00ff00", "#ff0000"};
		double quantity = 0.0;
		for (const char * color: colors){
			TreeSLD & entry = colorMap.addChild()(SLD::ColorMapEntry);
			entry->ctext = color;
			entry->set("quantity", quantity);
			quantity += 10.0;
		}

		DRAIN_TEST("style: entries", expectEqual, (int)colorMap.getChildren().size(), 3);
		DRAIN_TEST("style: user style", expectTrue, sld[SLD::NamedLayer].hasChild(SLD::UserStyle));
		DRAIN_TEST("style: user style name", expectEqual, sld[SLD::NamedLayer][SLD::UserStyle][SLD::Name]->getText(), "my_style");

		const std::string s = render(colorMap);
		DRAIN_TEST("style: color map", expectEqual, s,
				"<ColorMap type=\"intervals\">\n"
				"  <ColorMapEntry color=\"#000000\" quantity=\"0\"/>\n"
				"  <ColorMapEntry color=\"#00ff00\" quantity=\"10\"/>\n"
				"  <ColorMapEntry color=\"#ff0000\" quantity=\"20\"/>\n"
				"</ColorMap>\n");

		const std::string doc = renderDoc(sld);
		DRAIN_TEST("style: names in order", expectTrue,
				doc.find("<NamedLayer>") < doc.find("<UserStyle>") &&
				doc.find("<UserStyle>") < doc.find("<FeatureTypeStyle>") &&
				doc.find("<FeatureTypeStyle>") < doc.find("<Rule>") &&
				doc.find("<Rule>") < doc.find("<RasterSymbolizer>") &&
				doc.find("<RasterSymbolizer>") < doc.find("<ColorMap "));
		DRAIN_TEST("style: opacity", expectTrue, doc.find("<Opacity>1.0</Opacity>") != std::string::npos);
	}
}


int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << drain::TypeName<NodeSLD>::str() << " demo \n";

	TreeSLD sld;
	TreeSLD & colorMap = createStyleSkeleton(sld, "demo_style");
	colorMap->set("type", "ramp");
	TreeSLD & low = colorMap.addChild()(SLD::ColorMapEntry);
	low->ctext = "#0000ff";
	low->set("quantity", -32);
	TreeSLD & high = colorMap.addChild()(SLD::ColorMapEntry);
	high->ctext = "#ff0000";
	high->set("quantity", 60);
	high->set("label", "hot");

	std::cout << sld;

	return 0;
}
