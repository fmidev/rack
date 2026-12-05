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

#ifndef STRINGMAPPER_H_
#define STRINGMAPPER_H_

#include <map>
#include <list>
#include <sstream>

#include <drain/Enum.h>
#include <drain/RegExp.h>
#include <drain/Sprinter.h>

#include "IosFormat.h"
#include "Time.h"
#include "VariableFormatter.h"

namespace drain {

/// A helper class that works as a literal or a variable in StringMapper.
/**  Stringlet is a std::string that is used either literally or as a variable name referring to an
 *   entry in a map (values of which can be of any type).
 *
 *   When a StringMapper parses a given std::string, it splits the std::string to segments containing
 *   literals and variables, in turn. The result is stored in a list.
 *
 *   Examples:
 *
 *   Supports also empty format string, for example ${name|}, since perhaps an empty variable value, like ${name|$FORMAT}
 *
 *
 *   \see StringMapper
 *
 */
class Stringlet: public std::string {
public:

	/// Default functor
	/**
	 *  \param s - string that should be treated either as a literal or variable (with optional formatting)
	 */
	inline
	Stringlet(const std::string & s = "", bool isVariable = false){ //  : isVar(isVariable) { // std::string(s),

		// Split to format with '|'
		if (isVariable){
			// Supports also empty format string, for example ${name|}
			// Since perhaps an empty variable value, like ${name|$FORMAT}
			// StringTools::split2(s, *this, format, '|');
			setVariable(s);
		}
		else {
			setLiteral(s);
			// assign(s);
		}

	};

	inline
	Stringlet(const std::string & s, const std::string & format) : std::string(s), isVar(true), format(format) {
	};

	/// Copy constructor.
	Stringlet(const Stringlet & s) : std::string(s), isVar(s.isVar), format(s.format) {
	}

	// How to flag isVariable?
	inline
	Stringlet(char c) : std::string(1, c), isVar(false) {
	};

	inline
	bool isVariable() const { return isVar; };

	/// Set type to variable or literal
	/** Contradictory! Consider x = "| Title | Description |"
	inline
	void setVariable(bool isVariable=true) {
		if (!isVar){
			StringTools::split2(*this, *this, format, '|');
			isVar = isVariable;
		}
	};
	inline
	void setFormat(const std::string &s) {
		setVariable(...)
		format.assign(s);
		isVar = true;
	};
	*/

	/// Assing a value as a literal.
	inline
	void setLiteral(const std::string &s) {
		assign(s);
		format.clear();
		isVar = false;
	};

	inline
	void setVariable(const std::string & s) {
		// std::cerr << "TEST" << std::endl;
		StringTools::split2(s, *this, format, '|');
		isVar = true;
		// std::cerr << "TEST-DONE" << std::endl;
	}

	inline
	void setVariable(const std::string & key, const std::string & fmt) {
		assign(key);
		format.assign(fmt);
		isVar = true;
	};


	/// Return the internal string as is.
	/**
	 */
	inline
	const std::string & getStr() const {
		return *this;
	};

	/// Return the internal formatting string.
	/**
	 */
	inline
	const std::string & getFormat() const {
		return format;
	};


	// Consider!
	// But has to share variable syntax ${...} with string mapper(s), which recognizes it...
	// std::ostream & toStream(std::ostream & ostr, std::map<std::string, T> & environment, bool clearMissing=true){}

protected:

	bool isVar;

	std::string format;

public:

};


/// Prints a literal as such, and a variable as ${name} or, if it has a format, as ${name|format}.
/**
 *  The format is included so that a variable kept unexpanded (see StringMapper::KEEP_MISSING_VARIABLE)
 *  can still be expanded and formatted correctly in a later pass.
 */
inline
std::ostream & operator<<(std::ostream & ostr, const Stringlet & s) {
	if (s.isVariable()){
		ostr << "${" << (const std::string &) s;
		if (!s.getFormat().empty()){
			ostr << '|' << s.getFormat();
		}
		return ostr << '}';
	}
	else
		return ostr << (const std::string &) s;
}






/// Expands a std::string containing variables like "Hello, ${name}!" to a literal std::string.
/**
 *  A tool for expanding variables embedded in a std::string to literals.
 *  The input variables are provided as a map, which is allowed to change dynamically.
 *  The input std::string, issued with parse(), contains the variables as "${key}", a
 *  format familiar in Unix shell, or "${key|format}" if the value should be formatted, see VariableFormatter.
 *  The shell shorthand "$key" (without braces) is not supported: it is taken as a literal.
 *
 *  StringMapper parses a given std::string, it splits the std::string into segments containing
 *  literals and variables in turn.
 *  The result is stored in a list of Stringlet:s. The variables are provided to a StringMap
 *  by means of a std::map<std::string,T> .
 *
 *  \example StringMapper-example.cpp
 *
 *  \see Stringlet
 */
class StringMapper : public std::list<Stringlet> {

public:

	/// Default constructor.
	/**
	 * \param format - string containing variables like \c ${name}
	 * \param validChars - allowed characters in variable names, ie inside braces.
	 * \param formatting - support post processing of variable value (number rounding, string operations)
	 *
	 */
	StringMapper(const std::string & format = "", const std::string & validChars = "[a-zA-Z0-9_]+", bool formatting=true): validChars(validChars), formatting(formatting)
	{
		// setValidChars(validChars); updates regExp only upon parse()
		regExp.setFlags(REG_EXTENDED);
		if (!format.empty()){
			parse(format);
		}
	};

	/// Copy constructor copies the parsed string and the regExp
	inline
	StringMapper(const StringMapper & mapper) : std::list<Stringlet>(mapper), validChars(mapper.validChars), formatting(mapper.formatting), regExp(mapper.regExp) { //  Buggy: regExp(mapper.regExp) {
	}

	/// Initialize with the given RegExp // REMOVE!
	inline
	StringMapper(const RegExp & regexp, bool formatting=true) : validChars("??"), formatting(formatting), regExp(regexp)  {
	}



	inline
	StringMapper & setValidChars(const std::string & chars){
		this->validChars = chars;
		updateRegExp();
		return *this;
	}

	/// Enable variable formatting, followed by pipe '|'.
	/**
	 *  The formatting depends on the implementation. In this base class, VariableFormatter<T> is applied.
	 *
	 */
	inline
	StringMapper & enableFormatting(bool formatting){
		if (this->formatting != formatting){
			this->formatting = formatting;
			updateRegExp();
		}
		else {
			this->formatting = formatting;
		}
		return *this;
	}



	/// Converts a std::string containing variables like in "Hello, ${NAME}!" to a list of StringLet's.
	/**
	 *   The Stringlet list is internal.
	 *   \param s - string containing variables like in "Hello, ${NAME}!"
	 *   \param convertEscaped - convert backslash+letter segments to actual chars (\\t, \\n) first
	 */
	StringMapper & parse(const std::string &s, bool convertEscaped = false);

	/*
	/// Interpret commond special chars tab '\t' and newline '\n'.
	static
	std::string & convertEscaped(std::string &s);
	*/

	/// Return true, if all the elements are literal.
	bool isLiteral() const;

	/// Output a concatenated chain of stringlets: literals as such and variables surrounded with "${" and "}"
	/**
	 *  Prints the mapper in its current state, ie. some variables may have been expanded to literals.
	 *
	 *  \param ostr - output stream
	 */
	inline
	std::ostream &  toStream(std::ostream & ostr) const {
		Sprinter::sequenceToStream(ostr, *this, Sprinter::emptyLayout);
		return ostr;
	}

	IosFormat iosFormat;

	enum handleMissing {
		REMOVE_MISSING_VARIABLE, //=0,
		KEEP_MISSING_VARIABLE    //=1,
	};

	/// Expands the variables in the last
	/**
	 *  \param ostr - output stream
	 *  \param variables - map of variables: (key,value) pairs
	 *  \param replace - [char] if given, replace undefined variable keys with this char, or empty (if 0), else (-1) leave variable entry
	 */
	template <class T>
	std::ostream &  toStream(std::ostream & ostr, const std::map<std::string,T> & variables, int replace = REMOVE_MISSING_VARIABLE,
			const VariableFormatter<T> &formatter = VariableFormatter<T>()) const {

		for (const Stringlet & stringlet: *this){

			if (stringlet.isVariable()){

				if (formatter.handle(stringlet.getStr(), stringlet.getFormat(), variables, ostr)){
					// std::cerr << __FILE__ << " ok stringlet variable: " << stringlet << std::endl;
					// Variable found and assigned.
				}
				else if (replace == KEEP_MISSING_VARIABLE){ // (replace < 0)
					ostr <<  stringlet; // is Variable -> use layout  "${variable}";
				}
				else if (replace != REMOVE_MISSING_VARIABLE){
					ostr << (char)replace;
				}
				// else: silently skip the variable.
			}
			else
				ostr << stringlet;
		};
		return ostr;
	}

	/// Expands the variables in the last parsed std::string to a std::string.
	/**
	 *  \param m - map containing variable values
	 *  \param replaceChar
	 */
	template <class T>
	std::string toStr(const std::map<std::string,T> & m, int replaceChar = REMOVE_MISSING_VARIABLE, const VariableFormatter<T> & formatter = VariableFormatter<T>()) const {
		std::stringstream s;
		toStream(s, m, replaceChar, formatter);
		return s.str();
	}

	/// Expands the variables \em in StringMapper, turning expanded variables to constants.
	/**
	 *  \par m    - map containing variable values
	 *  \par clear - if true, replace undefined variables with empty std::strings.
	 */
	template <class T>
	void expand(const std::map<std::string,T> &m, const VariableFormatter<T> & formatter=VariableFormatter<T>(), int replaceChar = KEEP_MISSING_VARIABLE) {  // bool clear=false
		for (Stringlet & stringlet: *this){
			if (stringlet.isVariable()){
				std::stringstream s;
				if (formatter.handle(stringlet.getStr(), stringlet.getFormat(), m, s)){
					stringlet.setLiteral(s.str());
				}
				else if (replaceChar == REMOVE_MISSING_VARIABLE) {
					stringlet.setLiteral("");
				}
			}
		};
	}


	/// Dumps the list of StringLet's
	template <class T>
	std::ostream &  debug(std::ostream & ostr, const std::map<std::string,T> &m ) const {

		const VariableFormatter<T> formatter;

		ostr << "StringMapper '"<< "', RegExp='" << regExp << "', " <<  size() << " segments:\n";
		//StringMapper::const_iterator it;
		for (const auto & entry: *this){
			ostr << "  ";
			if (entry.isVariable()){
				ostr  << entry << "=";
				if (!formatter.handle(entry, m, ostr)){
					ostr << "???";
				}
			}
			else {
				// Literal
				ostr << "'" << entry << "'";
			}
			ostr << '\n';
		};

		return ostr;
	}


protected:

	void updateRegExp();

	StringMapper & parse(const std::string &s, RegExp &r);

	std::string validChars;
	bool formatting;

	RegExp regExp;
	//  | REG_NEWLINE |  RE_DOT_NEWLINE); // | RE_DOT_NEWLINE); //  | REG_NEWLINE |  RE_DOT_NEWLINE

};

inline
std::ostream & operator<<(std::ostream & ostr, const StringMapper & strmap){
	return strmap.toStream(ostr);
}

DRAIN_TYPENAME(StringMapper);
DRAIN_TYPENAME(StringMapper::handleMissing);

DRAIN_ENUM_DICT(StringMapper::handleMissing);


} // NAMESPACE

#endif /* STRINGMAPPER_H_ */

// Drain
