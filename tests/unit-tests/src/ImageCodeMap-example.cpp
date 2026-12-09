 /*
    Copyright 2001 - 2020  Markus Peura, Finnish Meteorological Institute (First.Last@fmi.fi)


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

 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{BeanLike,FileInfo,FilePath,Histogram,Input,JSON,Output,StringMapper,StyleXML,TextReader,TreeXML,XML}.cpp
 REQUIRE: drain/image/{Alignment,AlignSVG,AlignAnchorSVG,Geometry,Palette,PaletteEntry,SVG,TransformSVG,TreeSLD,TreeSVG}.cpp
 TreeUtilsSVG


 g + -I. drain/examples/ImageCodeMap-example.cpp drain/util/{Caster,Castable,JSONwriter,JSON,RegExp,StringTools,TextReader,Variable,Log}.cpp -o ImageCodeMap-example

*/
  // -I. drain/examples/ImageCodeMap-example.cpp drain/util/JSON.cpp -o ImageCodeMap-example

#include <vector>
#include <list>
#include <set>

#include <iostream>
#include <sstream>
#include <cstring>

#include <drain/util/BeanLike.h>
#include <drain/util/JSON.h>
#include <drain/util/ValueScaling.h>
#include <drain/util/Histogram.h>
#include <drain/util/VariableMap.h>
#include <drain/util/Test.h>
#include <drain/image/Legend.h>
#include <drain/image/Palette.h>


/// A realistic palette, defined in a separate file as a brace-enclosed initializer list (like in the built-in palettes of Rack).
/**
 *   Contains: title, special codes (nodata, undetect) and 11 intensity thresholds, from -32 to 60.
 */
drain::image::Palette getReflectivityPalette(){
	drain::image::Palette palette;
	palette =
	#include "ImageCodeMap-example.inc"
			;
	return palette;
}


/// Compact C++ style presentation of an entry, with elements as numbers, for comparisons in tests.
template <class T>
std::string cpp(const T & x){
	return drain::sprinter(x, drain::Sprinter::cppLayout).str();
}

template <class T>
std::string toStr(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}


void run_tests_entry(){

	using drain::Test;
	using drain::image::PaletteEntry;

	// Default entry: no colour, opaque, visible
	{
		PaletteEntry e;
		DRAIN_TEST("entry: default colour count", expectEqual, (int)e.color.getElementCount(), 0);
		DRAIN_TEST("entry: default alpha",   expectEqual, e.alpha, 255.0);
		DRAIN_TEST("entry: default hidden",  expectFalse, e.hidden);
		DRAIN_TEST("entry: default code",    expectEqual, e.code, "");
	}

	// Constructor: colour only (and optionally alpha)
	{
		PaletteEntry gray = {{1.0}};
		DRAIN_TEST("entry {{1.0}}: colour count", expectEqual, (int)gray.color.getElementCount(), 1);
		DRAIN_TEST("entry {{1.0}}: alpha", expectEqual, gray.alpha, 255.0);

		PaletteEntry e = {{1.0, 2.0, 3.0}, 0.5};
		DRAIN_TEST("entry {color, alpha}: colour count", expectEqual, (int)e.color.getElementCount(), 3);
		DRAIN_TEST("entry {color, alpha}: green", expectEqual, e.color.get<double>(1), 2.0);
		DRAIN_TEST("entry {color, alpha}: alpha", expectEqual, e.alpha, 0.5);
		DRAIN_TEST("entry {color, alpha}: no label", expectEqual, e.label, "");
		DRAIN_TEST("entry {color, alpha}: C++ layout", expectEqual, cpp(e), "{{\"label\",\"\"},{\"color\",{1,2,3}},{\"alpha\",0.5}}");
		DRAIN_TEST("entry {color, alpha}: stream", expectEqual, toStr(e), "1.0\t2.0\t3.0\t0.5");

		PaletteEntry opaque = {{1.0, 2.0, 3.0}};
		DRAIN_TEST("entry: opaque alpha is not written", expectEqual, toStr(opaque), "1.0\t2.0\t3.0");

		PaletteEntry pentti;
		pentti = {{1.0, 2.0, 3.0}, 0.5, false};
		DRAIN_TEST("entry: assigned from list", expectEqual, toStr(pentti), "1.0\t2.0\t3.0\t0.5");
	}

	// Constructor: label (also used as code), colour, alpha
	{
		PaletteEntry e = {"Text", {1.0, 2.0, 3.0}, 0.5};
		DRAIN_TEST("entry {label,...}: label", expectEqual, e.label, "Text");
		DRAIN_TEST("entry {label,...}: code defaults to label", expectEqual, e.code, "Text");
		DRAIN_TEST("entry {label,...}: alpha", expectEqual, e.alpha, 0.5);
		DRAIN_TEST("entry {label,...}: not hidden", expectFalse, e.hidden);

		PaletteEntry full = {"c1", "Label", {1.0, 2.0, 3.0}, 255.0, true};
		DRAIN_TEST("entry {code,label,...}: code",  expectEqual, full.code, "c1");
		DRAIN_TEST("entry {code,label,...}: label", expectEqual, full.label, "Label");
		DRAIN_TEST("entry {code,label,...}: hidden", expectTrue, full.hidden);
		DRAIN_TEST("entry {code,label,...}: C++ layout", expectEqual, cpp(full),
				"{{\"label\",\"Label\"},{\"color\",{1,2,3}},{\"code\",\"c1\"},{\"hidden\",true}}");
	}

	// Constructor: "key,value" form
	{
		PaletteEntry e = {
				{"label", "Missing data"},
				{"color", {240.0, 210.0, 140.0}},
				{"code", "tech.err.time"},
				{"alpha", 0.75},
		};
		DRAIN_TEST("entry {key,value}: label", expectEqual, e.label, "Missing data");
		DRAIN_TEST("entry {key,value}: code",  expectEqual, e.code, "tech.err.time");
		DRAIN_TEST("entry {key,value}: alpha", expectEqual, e.alpha, 0.75);
		DRAIN_TEST("entry {key,value}: colour count", expectEqual, (int)e.color.getElementCount(), 3);
		DRAIN_TEST("entry {key,value}: red", expectEqual, e.color.get<double>(0), 240.0);
		// Alpha must not be rounded (the fixed precision of one decimal is for colours)
		DRAIN_TEST("entry {key,value}: stream", expectEqual, toStr(e), "240.0\t210.0\t140.0\t0.75");

		// Copy constructor and assignment
		PaletteEntry copy(e);
		copy.color.set(1.0, 2.0, 3.0);
		DRAIN_TEST("entry: copy is independent of the original", expectEqual, e.color.get<double>(0), 240.0);
		DRAIN_TEST("entry: copy has its own colour", expectEqual, copy.color.get<double>(0), 1.0);
		DRAIN_TEST("entry: copy has the label", expectEqual, copy.label, "Missing data");

		PaletteEntry a;
		e.hidden = true;
		a = e;
		DRAIN_TEST("entry: assigned code",   expectEqual, a.code, "tech.err.time");
		DRAIN_TEST("entry: assigned label",  expectEqual, a.label, "Missing data");
		DRAIN_TEST("entry: assigned alpha",  expectEqual, a.alpha, 0.75);
		DRAIN_TEST("entry: assigned hidden", expectTrue, a.hidden);
		DRAIN_TEST("entry: assigned colour", expectEqual, (int)a.color.getElementCount(), 3);

		// Modifying colour
		a.color = {4.0, 5.0, 6.0};
		DRAIN_TEST("entry: colour = {...}", expectEqual, a.color.get<double>(0), 4.0);
		a.color.set(11.1, 22.2, 33.3);
		DRAIN_TEST("entry: colour.set(...)", expectEqual, cpp(a),
				"{{\"label\",\"Missing data\"},{\"color\",{11.1,22.2,33.3}},{\"code\",\"tech.err.time\"},{\"alpha\",0.75},{\"hidden\",true}}");
		a.label = "something";
		DRAIN_TEST("entry: label assigned directly", expectEqual, a.getParameters()["label"].toStr(), "something");
	}

	// Title-only entry (hidden): used for "title" and "comment" of palettes
	{
		PaletteEntry e("Title only");
		DRAIN_TEST("entry(label): label", expectEqual, e.label, "Title only");
		DRAIN_TEST("entry(label): hidden", expectTrue, e.hidden);
		DRAIN_TEST("entry(label): code", expectEqual, e.code, "");
	}

	// Colour as a hexadecimal string; alpha in colour vector
	{
		PaletteEntry e = {{255.0, 128.0, 0.0}};
		std::string hex;
		e.getHexColor(hex, "#");
		DRAIN_TEST("entry: hex colour", expectEqual, hex, "#ff8000");

		PaletteEntry rgba = {{10.0, 20.0, 30.0, 0.5}};
		rgba.checkAlpha();
		DRAIN_TEST("entry: alpha from the fourth element", expectEqual, rgba.alpha, 0.5);
	}
}


void run_tests_codemap(){

	using drain::Test;

	// ImageCodeMap with simple entry type; Legend is the same with std::string entries
	{
		drain::Legend legend;
		legend[2]  = "eka";
		legend[12] = "toka";
		legend[5]  = "kolkka";
		DRAIN_TEST("legend: size", expectEqual, (int)legend.size(), 3);
		DRAIN_TEST("legend: sorted by threshold", expectEqual, legend.begin()->second, "eka");
		DRAIN_TEST("legend: last", expectEqual, legend.rbegin()->second, "toka");
		DRAIN_TEST("legend: retrieve between thresholds", expectEqual, legend.retrieve(6.0)->second, "kolkka");
		DRAIN_TEST("legend: retrieve at threshold", expectEqual, legend.retrieve(12.0)->second, "toka");
		DRAIN_TEST("legend: retrieve above all", expectEqual, legend.retrieve(1000.0)->second, "toka");
		DRAIN_TEST("legend: retrieve below all gives the first", expectEqual, legend.retrieve(-1.0)->second, "eka");
	}

	// Constructors
	{
		drain::ImageCodeMap<std::string> fromList = {{1.0, "a"}, {2.0, "b"}};
		DRAIN_TEST("codemap: from list", expectEqual, (int)fromList.size(), 2);

		std::map<double,std::string> m = {{1.0, "a"}, {2.0, "b"}, {3.0, "c"}};
		drain::ImageCodeMap<std::string> fromMap(m);
		DRAIN_TEST("codemap: from std::map", expectEqual, (int)fromMap.size(), 3);
		DRAIN_TEST("codemap: from std::map, content", expectEqual, fromMap.at(3.0), "c");
	}
}


void run_tests_palette(){

	using drain::Test;
	using drain::image::Palette;
	using drain::image::PaletteEntry;

	// Initializer list: numeric keys are thresholds, strings are special codes, "title" and "comment" are metadata
	{
		Palette palette = {
			{"nodata", {{"label","Missing data"}, {"color",{240.0,210.0,140.0}}, {"code","tech.err.time"}} },
			{"time", {{"label","Timing problem"}, {"color",{240.0,140.0,220.0}}, {"code","tech.err.time"},{"alpha",1.0}} },
			{ 15.0, {"rain", {255.0,205.0,20.0}, 255.0} },
			{ 10.0, {{"label","Unclassified"}, {"color",{12.0,128.0,244.0}}, {"code","tech.class.unclass"}} },
			{  "title", {{"Test palette"}} },
			{  "comment", {{"A comment"}} },
			{ 20.0, {"rain", {255.0,205.0,20.0}, 255.0} } // list style
		};
		DRAIN_TEST("palette: thresholds", expectEqual, (int)palette.size(), 3);
		DRAIN_TEST("palette: special codes", expectEqual, (int)palette.specialCodes.size(), 2);
		DRAIN_TEST("palette: title", expectEqual, palette.title, "Test palette");
		DRAIN_TEST("palette: comment", expectEqual, palette.comment, "A comment");
		DRAIN_TEST("palette: sorted, first", expectEqual, palette.begin()->first, 10.0);
		DRAIN_TEST("palette: sorted, last", expectEqual, palette.rbegin()->first, 20.0);
		DRAIN_TEST("palette: label of 10", expectEqual, palette[10.0].label, "Unclassified");
		DRAIN_TEST("palette: code of 10", expectEqual, palette[10.0].code, "tech.class.unclass");
		DRAIN_TEST("palette: special entry", expectEqual, palette.specialCodes.at("nodata").label, "Missing data");
		// Alpha < 255 in any entry adds an alpha channel: 3 colour channels + 1 alpha
		DRAIN_TEST("palette: channels", expectEqual, toStr(palette.getChannels()), "3,1");
	}

	// The palette defined in the included file
	const Palette palette = getReflectivityPalette();
	{
		DRAIN_TEST("included: thresholds", expectEqual, (int)palette.size(), 11);
		DRAIN_TEST("included: special codes", expectEqual, (int)palette.specialCodes.size(), 2);
		DRAIN_TEST("included: title", expectEqual, palette.title, "Reflectivity dBZ");
		DRAIN_TEST("included: lowest threshold", expectEqual, palette.begin()->first, -32.0);
		DRAIN_TEST("included: highest threshold", expectEqual, palette.rbegin()->first, 60.0);
		DRAIN_TEST("included: channels (opaque RGB)", expectEqual, toStr(palette.getChannels()), "3,0");
		DRAIN_TEST("included: entry 16", expectEqual, cpp(palette.at(16.0)), "{{\"label\",\"rain\"},{\"color\",{255,205,20}},{\"code\",\"109,rain\"}}");
		DRAIN_TEST("included: empty label", expectEqual, palette.at(-24.0).label, "");
		DRAIN_TEST("included: empty label, code", expectEqual, palette.at(-24.0).code, "104,");
		DRAIN_TEST("included: special nodata", expectEqual, (int)palette.specialCodes.at("nodata").color.get<double>(0), 255);
		DRAIN_TEST("included: special undetect code", expectEqual, palette.specialCodes.at("undetect").code, "101,undetect");
	}

	// Retrieving entries by code
	{
		DRAIN_TEST("code: exact",            expectEqual, palette.getValueByCode("109,rain"), 16.0);
		DRAIN_TEST("code: exact, strict",    expectEqual, palette.getValueByCode("109,rain", false), 16.0);
		DRAIN_TEST("code: substring",        expectEqual, palette.getValueByCode("rain"), 16.0);
		DRAIN_TEST("code: case insensitive", expectEqual, palette.getValueByCode("RAIN"), 16.0);
		DRAIN_TEST("code: beginning",        expectEqual, palette.getValueByCode("109"), 16.0);
		// Of the codes containing "in" (106,insects 109,rain 111,intensive), the one ENDING with "in" is preferred.
		DRAIN_TEST("code: ending",           expectEqual, palette.getValueByCode("in"), 16.0);
		DRAIN_TEST("code: entry",            expectEqual, palette.getEntryByCode("hail").second.label, "hail");

		bool thrown = false;
		try {
			palette.getEntryByCode("zzz", false);
		}
		catch (const std::exception & e){
			thrown = true;
		}
		DRAIN_TEST("code: unknown, strict: exception", expectTrue, thrown);

		thrown = false;
		try {
			palette.getEntryByCode("rain", false); // partial match not accepted in strict mode
		}
		catch (const std::exception & e){
			thrown = true;
		}
		DRAIN_TEST("code: partial match, strict: exception", expectTrue, thrown);
	}

	// Retrieving entries by value
	{
		DRAIN_TEST("retrieve: below all", expectEqual, palette.retrieve(-100.0)->first, -32.0);
		DRAIN_TEST("retrieve: between",   expectEqual, palette.retrieve(7.9)->first, 0.0);
		DRAIN_TEST("retrieve: threshold", expectEqual, palette.retrieve(8.0)->first, 8.0);
		DRAIN_TEST("retrieve: above all", expectEqual, palette.retrieve(100.0)->first, 60.0);
	}

	// Look-up table: thresholds -32,-24,... are mapped with scaling (0.5, -32) to indices 0,16,...
	{
		const drain::ValueScaling scaling(0.5, -32.0);
		const Palette::lookup_t & lut = palette.createLookUp(typeid(unsigned char), scaling);
		DRAIN_TEST("lookup: size", expectEqual, (int)lut.size(), 256);
		DRAIN_TEST("lookup: byte size", expectEqual, lut.byteSize, 1);
		DRAIN_TEST("lookup: first",  expectEqual, lut[0]->first,   -32.0);
		DRAIN_TEST("lookup: before the second threshold", expectEqual, lut[15]->first, -32.0);
		DRAIN_TEST("lookup: second threshold",  expectEqual, lut[16]->first,  -24.0);
		DRAIN_TEST("lookup: before the last threshold", expectEqual, lut[183]->first, 40.0);
		DRAIN_TEST("lookup: last threshold",    expectEqual, lut[184]->first,  60.0);
		DRAIN_TEST("lookup: end", expectEqual, lut[255]->first, 60.0);

		const Palette::lookup_t & lutFloat = palette.createLookUp(typeid(double), scaling);
		DRAIN_TEST("lookup: floating point type not supported", expectEqual, (int)lutFloat.size(), 0);
	}

	// Building and refining
	{
		Palette two;
		two.addEntry(0.0,  0.0,   0.0,  0.0, "low",  "Low");
		two.addEntry(10.0, 100.0, 200.0, 50.0, "high", "High");
		DRAIN_TEST("addEntry: size", expectEqual, (int)two.size(), 2);
		DRAIN_TEST("addEntry: code", expectEqual, two[10.0].code, "high");
		DRAIN_TEST("addEntry: label", expectEqual, two[10.0].label, "High");
		DRAIN_TEST("addEntry: colour", expectEqual, cpp(two[10.0].color), "{100,200,50}");

		two.refine(5);
		DRAIN_TEST("refine: size", expectEqual, (int)two.size(), 6);
		std::vector<double> keys;
		for (const auto & entry: two){
			keys.push_back(entry.first);
		}
		DRAIN_TEST("refine: thresholds", expectEqual, drain::sprinter(keys).str(), "[0,2,4,6,8,10]");
		DRAIN_TEST("refine: interpolated colour", expectEqual, cpp(two[2.0].color), "{20,40,10}");
		DRAIN_TEST("refine: interpolated colour, 2", expectEqual, cpp(two[4.0].color), "{40,80,20}");

		two.reset();
		DRAIN_TEST("reset: thresholds", expectEqual, (int)two.size(), 0);
		DRAIN_TEST("reset: special codes", expectEqual, (int)two.specialCodes.size(), 0);
	}

	// Text format: write and read
	{
		Palette src = {
			{"title", {{"Round trip"}} },
			{"nodata", {"c-nodata", "nodata", {255.0, 255.0, 255.0}}},
			{0.0,  {"c0", "zero",   {0.0, 0.0, 0.0}}},
			{10.0, {"c1", "ten",    {100.0, 150.0, 200.0}, 0.75}},
			{20.0, {"c2", "twenty", {255.0, 255.0, 255.0}, 255.0, true}},
			{30.0, {"c3", "",       {1.0, 2.0, 3.0}}},
		};

		std::stringstream sstr;
		src.exportTXT(sstr);
		DRAIN_TEST("TXT: title on the first line", expectEqual, sstr.str().substr(0, 13), "# Round trip\n");

		Palette dst;
		dst.loadTXT(sstr);
		DRAIN_TEST("TXT: title", expectEqual, dst.title, "Round trip");
		DRAIN_TEST("TXT: size", expectEqual, (int)dst.size(), 4);
		DRAIN_TEST("TXT: code",  expectEqual, dst[10.0].code, "c1");
		DRAIN_TEST("TXT: label", expectEqual, dst[10.0].label, "ten");
		DRAIN_TEST("TXT: colour", expectEqual, (int)dst[10.0].color.get<double>(2), 200);
		DRAIN_TEST("TXT: alpha", expectEqual, dst[10.0].alpha, 0.75);
		DRAIN_TEST("TXT: alpha, opaque", expectEqual, dst[0.0].alpha, 255.0);
		DRAIN_TEST("TXT: hidden", expectTrue, dst[20.0].hidden);
		DRAIN_TEST("TXT: hidden label has no extra space", expectEqual, dst[20.0].label, "twenty");
		DRAIN_TEST("TXT: visible", expectFalse, dst[0.0].hidden);
		// An empty label is written as "?" and read back as empty
		DRAIN_TEST("TXT: empty label", expectEqual, dst[30.0].label, "");
		DRAIN_TEST("TXT: empty label, code", expectEqual, dst[30.0].code, "c3");
		// The code of a special entry is written, too. (The name of the entry is also its label in the file.)
		DRAIN_TEST("TXT: special code", expectEqual, dst.specialCodes.at("nodata").code, "c-nodata");
		DRAIN_TEST("TXT: special colour", expectEqual, (int)dst.specialCodes.at("nodata").color.get<double>(0), 255);
		// Entries read from a file have unsigned char colours; they must be printed as numbers
		DRAIN_TEST("TXT: C++ layout of a loaded entry", expectEqual, cpp(dst[10.0]),
				"{{\"label\",\"ten\"},{\"color\",{100,150,200}},{\"code\",\"c1\"},{\"alpha\",0.75}}");

		// The included palette has empty labels and special codes with codes:
		std::stringstream sstr2;
		palette.exportTXT(sstr2);
		Palette dst2;
		dst2.loadTXT(sstr2);
		DRAIN_TEST("TXT: included palette, size", expectEqual, (int)dst2.size(), 11);
		DRAIN_TEST("TXT: included palette, special codes", expectEqual, (int)dst2.specialCodes.size(), 2);
		DRAIN_TEST("TXT: included palette, code", expectEqual, dst2[16.0].code, "109,rain");
		DRAIN_TEST("TXT: included palette, colour", expectEqual, (int)dst2[16.0].color.get<double>(1), 205);
		DRAIN_TEST("TXT: included palette, empty label", expectEqual, dst2[-24.0].label, "");
		DRAIN_TEST("TXT: included palette, special code", expectEqual, dst2.specialCodes.at("undetect").code, "101,undetect");
	}

	// JSON and format exports
	{
		drain::JSONtree json;
		palette.exportJSON(json);
		DRAIN_TEST("JSON: title", expectEqual, json["metadata"]["title"].data.toStr(), "Reflectivity dBZ");
		DRAIN_TEST("JSON: entries (11 + 2 special)", expectEqual, (int)json["entries"].getChildren().size(), 13);
		DRAIN_TEST("JSON: label", expectEqual, json["entries"]["c0001"]["label"].data.toStr(), "noise");
		DRAIN_TEST("JSON: special", expectEqual, json["entries"]["special01"]["value"].data.toStr(), "nodata");

		std::stringstream fmt;
		palette.exportFMT(fmt, "${code}=${label}\\n");
		DRAIN_TEST("FMT: first lines", expectEqual, fmt.str().substr(0, 40), "103,noise=noise\n104,=\n105,=\n106,insects=");
	}

	// SLD export (GeoServer): the mapping of palette entries to ColorMapEntry elements.
	// The SLD element tree itself is tested in TreeSLD-example.
	{
		Palette pal = {
			{"title",   {{"Test Palette-1"}}},
			{"comment", {{"Some comment"}}},
			{"nodata",  {"nodata", "No data", {255.0, 255.0, 255.0}}},
			{0.0,       {"c0", "zero",    {0.0, 0.0, 0.0}}},
			{0.25,      {"c1", "quarter", {10.0, 20.0, 30.0}, 128.0}},
			{12.5,      {"c2", "half",    {40.0, 50.0, 60.0}}},
			{123.456,   {"c3", "hidden",  {70.0, 80.0, 90.0}, 255.0, true}},
			{1000.0,    {"c4", "big",     {255.0, 0.0, 0.0}}},
			{3e9,       {"c5", "huge",    {1.0, 2.0, 3.0}}},
		};

		drain::image::TreeSLD sld;
		pal.exportSLD(sld);
		typedef drain::image::SLD SLD;

		DRAIN_TEST("SLD: root", expectTrue, sld->typeIs(SLD::StyledLayerDescriptor));
		const drain::image::TreeSLD & style = sld[SLD::NamedLayer][SLD::UserStyle];
		DRAIN_TEST("SLD: style name from title", expectEqual, style[SLD::Name]->getText(), "test_palette_1");
		DRAIN_TEST("SLD: style title", expectEqual, style[SLD::Title]->getText(), "Test Palette-1");
		DRAIN_TEST("SLD: abstract from comment", expectEqual, style[SLD::Abstract]->getText(), "Some comment");

		const drain::image::TreeSLD & colorMap = style[SLD::FeatureTypeStyle][SLD::Rule][SLD::RasterSymbolizer][SLD::ColorMap];
		DRAIN_TEST("SLD: color map type", expectEqual, colorMap->getAttribute("type", std::string()), "intervals");
		// A special code (nodata) becomes a comment, a hidden entry is skipped: 1 + 5 elements
		DRAIN_TEST("SLD: color map elements", expectEqual, (int)colorMap.getChildren().size(), 6);

		std::stringstream sstr;
		drain::image::NodeSLD::toStream(sstr, colorMap);
		const std::string s = sstr.str();
		DRAIN_TEST("SLD: integer threshold", expectTrue, s.find("<ColorMapEntry color=\"#000000\" label=\"zero\" quantity=\"0\"/>") != std::string::npos);
		// Alpha 128 of 255 becomes opacity
		DRAIN_TEST("SLD: alpha as opacity", expectTrue, s.find("<ColorMapEntry color=\"#0a141e\" label=\"quarter\" opacity=\"0.501961\" quantity=\"0.25\"/>") != std::string::npos);
		// Regression: thresholds were written with two significant digits (12.5 -> "12")
		DRAIN_TEST("SLD: fractional threshold", expectTrue, s.find("label=\"half\" quantity=\"12.5\"") != std::string::npos);
		DRAIN_TEST("SLD: large threshold", expectTrue, s.find("label=\"big\" quantity=\"1000\"") != std::string::npos);
		DRAIN_TEST("SLD: threshold beyond int range", expectTrue, s.find("label=\"huge\" quantity=\"3000000000\"") != std::string::npos);
		DRAIN_TEST("SLD: hidden entry skipped", expectTrue, s.find("hidden") == std::string::npos);
		// A special code has no numeric quantity: its information is written as a comment, before the entries
		const std::string special = "<!-- special code 'nodata': color=#ffffff, label='No data' /-->";
		DRAIN_TEST("SLD: special code as a comment", expectTrue, s.find(special) != std::string::npos);
		DRAIN_TEST("SLD: special code before the entries", expectTrue, s.find(special) < s.find("<ColorMapEntry"));

		// XML special characters in the texts must be escaped; spaces are kept
		Palette xmlPal = {
			{"title",   {{"R&D <5 mm"}}},
			{"comment", {{"A & B"}}},
			{0.0,       {"c0", "zero", {0.0, 0.0, 0.0}}},
		};
		drain::image::TreeSLD xmlSld;
		xmlPal.exportSLD(xmlSld);
		const drain::image::TreeSLD & xmlStyle = xmlSld[SLD::NamedLayer][SLD::UserStyle];
		DRAIN_TEST("SLD: layer name, escaped", expectEqual, xmlSld[SLD::NamedLayer][SLD::Name]->getText(), "R&#38;D &#60;5 mm");
		DRAIN_TEST("SLD: style name, escaped", expectEqual, xmlStyle[SLD::Name]->getText(), "r&#38;d_&#60;5_mm");
		DRAIN_TEST("SLD: title, escaped", expectEqual, xmlStyle[SLD::Title]->getText(), "R&#38;D &#60;5 mm");
		DRAIN_TEST("SLD: abstract, escaped", expectEqual, xmlStyle[SLD::Abstract]->getText(), "A &#38; B");
	}

	// SVG legend: thresholds are written as text, next to the colour boxes
	{
		Palette pal = {
			{"title",   {{"Legend"}}},
			{"nodata",  {"nodata", "No data", {255.0, 255.0, 255.0}}},
			{0.0,       {"c0", "zero",    {0.0, 0.0, 0.0}}},
			{0.25,      {"c1", "quarter", {10.0, 20.0, 30.0}}},
			{12.5,      {"c2", "half",    {40.0, 50.0, 60.0}}},
			{123.456,   {"c3", "hidden",  {70.0, 80.0, 90.0}, 255.0, true}},
			{1234.5,    {"c4", "big",     {255.0, 0.0, 0.0}}},
			{3e9,       {"c5", "huge",    {1.0, 2.0, 3.0}}},
		};

		drain::image::TreeSVG svg;
		pal.exportSVGLegend(svg);
		std::stringstream sstr;
		drain::image::NodeSVG::toStream(sstr, svg);
		const std::string s = sstr.str();

		DRAIN_TEST("SVG legend: title", expectTrue, s.find(">Legend</text>") != std::string::npos);
		DRAIN_TEST("SVG legend: label", expectTrue, s.find(">quarter</text>") != std::string::npos);
		DRAIN_TEST("SVG legend: integer threshold", expectTrue, s.find(">0</text>") != std::string::npos);
		DRAIN_TEST("SVG legend: fraction", expectTrue, s.find(">0.25</text>") != std::string::npos);
		// Regression: two significant digits were used (12.5 -> "12", 1234.5 -> "1.2e+03")
		DRAIN_TEST("SVG legend: fractional threshold", expectTrue, s.find(">12.5</text>") != std::string::npos);
		DRAIN_TEST("SVG legend: large fractional threshold", expectTrue, s.find(">1234.5</text>") != std::string::npos);
		// Regression: thresholds were cast to int (3e9 -> -2147483648)
		DRAIN_TEST("SVG legend: threshold beyond int range", expectTrue, s.find(">3000000000</text>") != std::string::npos);
		DRAIN_TEST("SVG legend: hidden entry skipped", expectTrue, s.find(">hidden</text>") == std::string::npos);
	}

	// Palettes by name, with aliases
	{
		drain::image::PaletteMap palettes;
		palettes.get("main").title = "Main";
		palettes.addAlias("main", "alt");
		DRAIN_TEST("palette map: alias refers to the same palette", expectEqual, palettes.get("alt").title, "Main");
		DRAIN_TEST("palette map: alias does not add a palette", expectEqual, (int)palettes.size(), 1);
	}
}


void run_tests(){
	run_tests_entry();
	run_tests_codemap();
	run_tests_palette();
}


int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		drain::image::getImgLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	typedef drain::image::PaletteEntry Pentry;

	Pentry p1;

	Pentry p2 = {{1.0}};
	std::cout << p2 << '\n';

	Pentry p3 = {{1.0, 2.0, 3.0}, 0.5} ;
	std::cout << p3 << '\n';

	Pentry p4 = {"Text", {1.0, 2.0, 3.0}, 0.5} ;
	std::cout << p4 << '\n';

	Pentry p5 = {
				{"label","Missing data"},
				{"color", {240.0,210.0,140.0}},
				{"code","tech.err.time"},
				{"alpha", 0.75},
	};
	std::cout << p5 << '\n';

	p1 = {"Example", {1.0, 2.0, 3.0}, 0.5}; // This is probably implemented through right side constr + oper=()
	std::cout << p1 << '\n';

	drain::image::PaletteEntry pentti;
	pentti = {{1.0, 2.0, 3.0}, 0.5, false};
	std::cout << pentti << '\n';

	drain::image::Palette palette;
	palette = {
		{"nodata", {{"label","Missing data"}, {"color",{240.0,210.0,140.0}}, {"code","tech.err.time"}} },
		{"time", {{"label","Timing problem"}, {"color",{240.0,140.0,220.0}}, {"code","tech.err.time"},{"alpha",1.0}} },
		{ 15.0, {"rain", {255.0,205.0,20.0}, 255.0} },
		{ 10.0, {{"label","Unclassified"}, {"color",{12.0,128.0,244.0}}, {"code","tech.class.unclass"}} },
		{  "title", {{"Test palette"}} },
		{ 20.0, {"rain", {255.0,205.0,20.0}, 255.0} } // list style
	};
	drain::Sprinter::sequenceToStream(std::cout, palette, "\n", drain::Sprinter::cppLayout);
	std::cout << std::endl;

	palette = getReflectivityPalette();

	std::cout << std::endl;
	drain::Sprinter::sequenceToStream(std::cout, palette, "\n", drain::Sprinter::cppLayout);
	std::cout << std::endl;

	return 0;
}
