/*

MIT License

Copyright (c) 2023 FMI Open Development / Markus Peura, first.last@fmi.fi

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
/*
 * TreeSLD.h
 *
 *  Created on: Jun 24, 2012
 *      Author: mpeura
 */

#ifndef DRAIN_TREE_SLD
#define DRAIN_TREE_SLD

//#include "drain/util/EnumFlags.h"
#include "drain/util/FileInfo.h"
//#include "drain/util/Frame.h"
#include "drain/util/TreeXML.h"
#include "drain/util/UtilsXML.h"

namespace drain {

namespace image {

class NodeSLD;

typedef UnorderedMultiTree<NodeSLD,false, drain::NodeXML<>::path_t> TreeSLD;
//typedef drain::UnorderedMultiTree<NodeSLD,false, NodeXML<>::path_t> TreeSLD;

struct SLD {


	enum tag_t {
		UNDEFINED=XML::UNDEFINED,
		COMMENT=XML::COMMENT,
		CTEXT=XML::CTEXT,
		SCRIPT=XML::SCRIPT, // Not supported?
		Abstract = 10,
		ColorMap,
		ColorMapEntry,
		CssParameter,
		FeatureTypeStyle,
		Fill,
		Graphic,
		Mark,
		Name,
		NamedLayer,
		Opacity,
		PointSymbolizer,
		RasterSymbolizer,
		Rule,
		Size,
		StyledLayerDescriptor,
		Title,
		UserStyle,
		WellKnownName,
	};
	// check CTEXT, maybe implement in XML

};

} // image::




//template <>
//const Enum<image::SLD::tag_t>::dict_t Enum<image::SLD::tag_t>::dict;

DRAIN_ENUM_DICT(image::SLD::tag_t);

DRAIN_ENUM_OSTREAM(image::SLD::tag_t)



namespace image {

/// A node structure for drain::UnorderedMultiTree<NodeSLD>, compatible with TreeXML
/**
  \example TreeSLD-example.cpp

  Especially designed for RasterSymbolizer.
  https://docs.geoserver.org/latest/en/user/styling/sld/reference/rastersymbolizer.html#type

  \see drain::TreeXML


 */
class NodeSLD: public NodeXML<SLD::tag_t> {
public:


	static
	const drain::FileInfo fileInfo;


	/// Default constructor. Create a node of given type.
	NodeSLD(SLD::tag_t t = SLD::UNDEFINED);

	/// Copy constructor.
	NodeSLD(const NodeSLD & node);

	inline virtual
	~NodeSLD(){};

	/// Copy data from a node. (Does not copy subtree.)
	inline
	NodeSLD & operator=(const NodeSLD & node){
		XML::xmlAssignNode(*this, node);
		return *this;
	}

	/// Copy data from a node. (Does not copy subtree.)
	inline
	NodeSLD & operator=(const std::initializer_list<Variable::init_pair_t > &l){
		set(l);
		return *this;
	}

	template <class T>
	inline
	NodeSLD & operator=(const T & arg){
		set(arg);
		return *this;
	}

	/// Set attribute value, handling units in string arguments, like in "50%" or "640px".
	virtual
	void setAttribute(const std::string & key, const std::string &value) override;

	/// Set attribute value, handling units in string arguments, like in "50%" or "640px".
	virtual
	void setAttribute(const std::string & key, const char *value) override;

	/// Tell if this element is always written as a single (self-closing) tag, like <ColorMapEntry color="#ff0000" quantity="10"/>
	virtual
	bool isSingular() const override final;


protected:

	virtual
	void handleType() override final;

};



}  // image::

inline
std::ostream & operator<<(std::ostream &ostr, const image::NodeSLD & node){
	return node.nodeToStream(ostr);
}

inline
std::ostream & operator<<(std::ostream &ostr, const image::TreeSLD & tree){
	return image::NodeSLD::docToStream(ostr, tree);
}


}  // drain::





namespace drain {

DRAIN_TYPENAME(image::NodeSLD);
DRAIN_TYPENAME(image::SLD::tag_t);


template <>
const NodeXML<image::SLD::tag_t>::xml_default_elem_map_t NodeXML<image::SLD::tag_t>::xml_default_elems;


template <>
inline
void image::TreeSLD::initChild(image::TreeSLD & child) const {
	UtilsXML::initChildWithDefaultType(*this, child);
}


template <> // referring to Tree<NodeSLD>
inline
image::TreeSLD & image::TreeSLD::operator=(const std::initializer_list<std::pair<const char *,const Variable> > l){
	UtilsXML::assign(*this, l);
	return *this;
}


template <>
template <class T>
inline
image::TreeSLD & image::TreeSLD::operator=(const T & arg){
	UtilsXML::assign(*this, arg);
	return *this;
}

template <>
template <>
inline
image::TreeSLD & image::TreeSLD::operator=(const std::string & arg){
	UtilsXML::assignString(*this, arg);
	return *this;
}

/*
template <>
template <>
inline
image::TreeSLD & image::TreeSLD::operator=(const char * arg){
	UtilsXML::assignString(*this, arg);
	return *this;
}
*/


/*
template <>
template <>
image::TreeSLD & image::TreeSLD::operator=(const char *arg){
	return UtilsXML::assignString(*this, arg);
}
*/




// Important! Useful and widely used – but  fails with older C++ compilers ?
template <>
template <>
inline
image::TreeSLD & image::TreeSLD::operator()(const image::SLD::tag_t & type){
		return UtilsXML::setType(*this, type);
}

/*
template <>
inline
image::TreeSLD & image::TreeSLD::addChild(){ // const image::TreeSLD::key_t & key
	return UtilsXML::addChild(*this);
}
*/

/*
template <> // for T (Tree class)
template <> // for K (path elem arg)
bool image::TreeSLD::hasChild(const image::svg::tag_t & type) const;
*/

/// Defined in TreeSLD.cpp. Must be declared here, otherwise the generic template is instantiated (and fails to link).
template <> // for T (Tree class)
template <> // for K (path elem arg)
bool image::TreeSLD::hasChild(const image::SLD::tag_t & type) const;

template <> // for T (Tree class)
template <> // for K (path elem arg)
image::TreeSLD & image::TreeSLD::operator[](const image::SLD::tag_t & type);

template <> // for T (Tree class)
template <> // for K (path elem arg)
const image::TreeSLD & image::TreeSLD::operator[](const image::SLD::tag_t & type) const ;

} // drain::

#endif // DRAIN_TREE_SLD

