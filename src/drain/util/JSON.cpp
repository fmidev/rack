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



#include <drain/TypeUtils.h>
#include "JSON.h"

namespace drain
{


FileInfo JSON::fileInfo("json");


template <>
const drain::JSONtree drain::JSONtree::emptyNode;

void JSON::readValue(const std::string & s, Castable & v, bool keepType){
	std::istringstream istr(s);
	readValue(istr, v, keepType);
};

void JSON::readValue(std::istream & istr, Castable & v, bool keepType){

	drain::Logger mout(__FILE__, __FUNCTION__);

	std::string value;

	/*
	if ((keepType && v.isString()) || !v.typeIsSet()){
		std::getline(istr, value);
		value = StringTools::trim(value, "'\" \t\r\n");
		mout.warn("istr.readline: ", value);
		v = value;
		return;
	}
	*/

	TextReader::skipWhiteSpace(istr);

	int c = istr.peek();
	switch (c) {
	// consider: flag to support:
	// case '\'': // STRING
	case '"': // STRING
		istr.get();
		v = TextReader::scanSegment(istr, "\"");
		istr.get();
		break;
	case '{': // OBject, but yes, as STRING
		istr.get();
		v = TextReader::scanSegment(istr, "}");
		istr.get(); // swallow '}'
		break;
	case '[': // ARRAY TODO: chars/integer/float handling
		istr.get();
		value = TextReader::scanSegment(istr, "]");
		istr.get(); // swallow ']'
		if (value.find_first_of("[]") != std::string::npos){
			mout.warn("Arrays of arrays not supported (value='", value, "')");
		}
		JSON::readArray(value, v);
		break;
	default: // numeric
		value = TextReader::scanSegment(istr, "},\t\n\r"); // 2023/03 dropped space ' '
		//value = TextReader::scanSegment(istr, "}, \t\n\r"); // 2023/01 re-added ','
		//value = TextReader::scanSegment(istr, "} \t\n\r"); // 2023/01 dropped ','
		if (!(keepType && v.typeIsSet())){
			const std::type_info & type = TypeUtils::guessType(value);
			v.requestType(type);
		}
		long long int hex = 0;
		if (TypeUtils::parseHexadecimal(value, hex)){
			v = hex; // Castable converts "0x1F" to 0, so convert explicitly
		}
		else {
			v = value;
		}
		// mout.warn("Converted to numeric: str '", value, "' => ", v);
		/*
		mout.warn() << "Numeric: str '" << value <<"' => ";
		v.debug(mout);
		mout << " peek:" << (char)istr.peek();
		mout << mout.endl;
		*/
		//break;
	}
	//completed = true;

}


void JSON::readArray(const std::string & s, Castable & v){

	v.clear();

	std::vector<std::string> values;
	drain::StringTools::split(s, values, ',', " '\t\n\r");

	// TODO: recurse values twice such that they become converted trough friendly types (esp. true => 1)
	const std::type_info & atype = TypeUtils::guessArrayType(values);
	// Likewise, Type::getCompatibleType(typeid(bool), typeid(float));
	v.requestType(atype);

	// REVISED: in a numeric array, the words true and false are converted to 1 and 0. Earlier they became 0, as non-numeric strings.
	if ((atype != typeid(bool)) && (atype != typeid(std::string))){
		for (std::string & value: values){
			if (TypeUtils::trueRegExp.test(value)){
				value = "1";
			}
			else if (TypeUtils::falseRegExp.test(value)){
				value = "0";
			}
		}
	}

	v = values;

}

template <>
std::ostream & JSON::treeToStream(std::ostream & ostr, const JSONtree & tree, const drain::SprinterLayout & layout, short indent){


	const bool DATA     = !tree.data.empty();
	// const bool CHILDREN = !tree.empty(); // Check: is this potentially overridden to (children.empty() && data.empty())
	const bool CHILDREN = tree.hasChildren(); // Check: is this potentially overridden to (children.empty() && data.empty())

	if (tree.data.isString() && tree.data.empty()){
		ostr << layout.stringChars.prefix  << layout.stringChars.suffix;
		if (CHILDREN){
			drain::Logger mout(__FILE__, __FUNCTION__);
			mout.error("JSON structure error: string data (yet empty) combined with substructure");
		}
		return ostr;
	}

	if (!(DATA||CHILDREN)){
		// Also empty element should return something, here {}, but could be "" or null ?
		ostr << layout.mapChars.prefix  << layout.mapChars.suffix; // '\n'; // remove debug-space
		/*
		if (!DATA){
			ostr << layout.mapChars.prefix  << "   " << layout.mapChars.suffix;
		}
		else {
			ostr << layout.mapChars.prefix  << ' ' << layout.mapChars.suffix;
		}
		*/
		// ostr << layout.mapChars.prefix  << ' ' << layout.mapChars.suffix;
		return ostr;
	}

	/*
	if (!CHILDREN){
		// Also empty element should return something, here {}, but could be "" or null ?
		// ostr << layout.mapChars.prefix  << ' ' << layout.mapChars.suffix; // '\n'; // remove debug-space
		ostr << layout.mapChars.prefix  << '' << layout.mapChars.suffix;
		return ostr;
	}
	*/

	const std::string pad(2*indent, ' ');

	if (DATA){
		drain::Sprinter::toStream(ostr, tree.data, layout);
		return ostr; // = practically exclusive, so return
	}

	ostr << layout.mapChars.prefix; // << '\n';
	//ostr << layout.pairChars.prefix;
	ostr << '\n';

	if (CHILDREN){
		char sep = 0;
		for (const auto & entry: tree){
			if (sep){
				ostr << sep;
				ostr << '\n';
			}
			else {
				sep = layout.mapChars.separator;
			}
			//ostr << pad << "  " << '"' << entry.first << '"' <<  layout.pairChars.separator << ' ';  // if empty?
			ostr << pad << "  ";  // if empty?
			if (layout.pairChars.prefix)
				ostr << layout.pairChars.prefix;
			ostr << '"' << entry.first << '"' <<  layout.pairChars.separator << ' ';  // if empty?
			treeToStream(ostr, entry.second, layout, indent+1); // recursion
			if (layout.pairChars.suffix)
				ostr << layout.pairChars.suffix;
		}
		ostr << '\n';
	}

	// if (layout.mapChars.suffix)
	ostr << pad << layout.mapChars.suffix; // << '\n';

	return ostr;
}

} // drain::



// Drain
