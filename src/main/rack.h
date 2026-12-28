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

#ifndef __RACK_API__
#define __RACK_API__

#include <drain/Version.h>
#define RACK_VERSION drain::Version<>(22,2,3)
#define RACK_STAMP "Rack_fmi.fi"



/**
 *  Version history:
 * 
 *  Version 22.0
 *  - aMarkSector - for beam blocking
 *  Release 22.0.1
 *  - Separated drain::TreeExtractorHTML
 *  Release 22.0.2
 *  - GeoTIFF, GDAL_METADATA: added Items: UNDETECT, NODATA (equals GDAL_NODATA)
 *  Version 22.1
 *  - Input --select , if set, affects already upon cInit
 *  Release 22.1.1
 *  --helpTable
 *  Release 22.1.2
 *  --Stringlet stores formatting
 *  Release 22.1.3
 *  - JSONtree output with empty string data fixed
 *  Release 22.1.4
 *  - JSONtree output with single char and string fixed (writing zero char removed)
 *  Release 22.1.5
 *  - drain::Test
 *  Release 22.1.6
 *  - More tests
 *  Version 22.2.0
 *  --pathPrefix = --inputPrefix + --outputPrefix
 *  - DRAIN_CMD_INSTALL
 *  Version 22.2.1
 *  --createTestVolume
 *  Version 22.2.2
 *  --pCappi : height range
 *  Version 22.2.3
 *  --ouputPalette : legend implemented using drain SVG tools (AlignSVG)

 *
 *  Version 21.0
 *  - HDF5 output: write chunk size; set Conventions only if unset
 *  Release 21.0.1
 *  - Removed rack::ImagePanel (now in drain)
 *  Release 21.0.2
 *  - SVG image element transform tests
 *  Release 21.0.4
 *  - TransformerSVG
 *  Version 21.1, 21.2
 *  - Quay.io test
 *  Version 21.3
 *  - undetectQualityCoeff, default=0.95;
 *  Version 21.3.1
 *  - Minor changes for RHEL environments
 *  Version 21.3.2
 *  - distanceWeight
 *  Version 21.4
 *  - modifyQuality (removed distanceWeight)
 *  - select cleared after outputFile
 *  Release 21.4.1
 *  - Python fixes
 *  Version 21.5
 *  - Fixed typos and minor bugs causing warnings
 *  Version 21.6
 *  - Claude based checks and small edits
 *  Release 21.6.0
 *  --select applies directly to output file (no --delete needed)
 *  Release 21.6.1
 *  --delete attribute bug detected
 *  Release 21.6.2
 *  - DataModifier: revised data selection (exclusion)
 *  --delete param 'attribute' added
 *  Release 21.6.3--
 *  - Removed debug output
 *  - Debugging quay.io build problem
 *  - Small adjustments in internal documentation
 *  Version 21.7
 *  - Accumulator fields: w - WEIGHT, W - WEIGHT_GLOBAL
 *  --append data,qualityGroup=dataset - choose group for quality, in cCreate
 *  - Fix: getHi5() does not return empty (parallel computing)
 *  Release 21.7.1
 *  - Fix: C++14 nullptr_t issues
 *  Version 21.8
 *  - Polar accumulation: --pExtract supports field names ("DATA,WEIGHT,COUNT"), not only "dwsc".
 *  Release 21.8.1
 *  - Fix: relative Doppler speed scale back to plain "VRAD".
 *  Release 21.8.2
 *  - Fix: outputTree, empty nodes back
 *  - Cart2PolarOp, --cPolar rscale=500,lon=21.64,lat=60.12
 *  Version 21.9
 *  - PVOL/SCAN automagic: single sweeps extracted from a volume will have object=SCAN
 *  Version 21.9.1
 *  - Fix: Data::copyEncoding(EncodingODIM), affected CumulativePolarOp
 *  Release 21.9.2
 *  - CI/CD test. Identical with 21.9.1.
 *
 *
 *  Version 20
 *  - Revised SVG output, including gPanel and gRadarLabel
 *  - VsCode support for C++11, and revised Makefile
 *  Version 20.0
 *  - Pruned #include:s
 *  Version 20.1
 *  - addPolar: fixed default encoding
 *  - SourceODIM: WIGOS more 2.4 sensitive
 *  Version 20.2
 *  - CumulativeProductOp: fixed encoding (when using src)
 *  - Removed CmdOutputQuantity
 *  Version 20.3
 *  - Convert re-factored
 *  Version 20.4
 *  - gLayout HORZ,INCR_HORZ:DECR_VERT -> gLayout HORZ,UP,RIGHT
 *  Release 20.4.1
 *  - encoding: type change
 *  Release 20.4.2beta
 *  - graphics style fix
 *  - encoding: type bug reappeared...
 *  Release 20.4.2
 *  - graphics style fix
 *  - encoding: type bug probably nailed
 *  Release 20.4.3
 *  - RadarDataPicker: removed obsolete member 'ref'
 *  Version 20.5beta
 *  --for: command line structure for loop
 *  Version 20.5
 *  --for: command line structure for loop
 *  - outputImage PNG: fixed encoding request (was skipped without explicit --select)
 *  Release 20.5.1
 *  - SVG: redesigning MASK and CLIP: ensure for panels
 *  Release 20.5.2
 *  --delete 'all' added
 *  - revised input sweep/volume file triggering
 *  Release 20.5.3
 *  -- inputFile: better *.lst vs *.vol separation and triggering logic
 *  Release 20.5.4
 *  - Rename --for back to --forEach due to name conflict in Python with 'def for(...)'
 *  Release 20.5.5
 *  --pVerticalProfile distance unit change km -> m ; now warns if small numbers (kms)
 *  Version 20.6 beta
 *  - New namespace odim
 *  - Graphics: redesigned VectorImagePanel, CLIPPER, cRect
 *  - Todo: (p)reserve slot for ${composite-name} (file-independently) and finally raise FLOATER
 *  - GeoFrame bbox conversions
 *  Version 20.6 beta2
 *  - XML sets ID only upon explicit request
 *  Version 20.6
 *  - Partially revised imagePanelGroup (mouse interaction)
 *  Version 20.6.1
 *  - Tree: proper swapData() through template specification: NodeHi5::swap, NodeSVG::swap, ...
 *  - Partially revised imagePanelGroup (mouse interaction)
 *  Release 20.6.2
 *  - ImagePanel object
 *  Version 20.7
 *  - Fixed text alignment (gLabel)
 *  - TextPanel object
 *  - setUserAttribute, getUserAttribute with XML::USER_ATTR_PREFIX="data-"
 *  - SVG margin now plain (not linked) Variable
 *  Release 20.7.1
 *  - MouseXML: shared event handling
 *  Release 20.7.2
 *  - MouseSVG: combined mouse event initialisation and handling
 *  Version 20.8beta
 *  - ImagePanelSVG - cCoord, cRect, cData using shared code & objects
 *  Release 20.8.2
 *  - JavaScript //?#include header
 *  - Reorganized JS code
 *  Release 20.8.3
 *  - FileGeoTIFF::close(): removed GeoTIFF version debugging
 *  Release 20.8.4
 *  - Renamed MouseXML2 to MouseEventXML
 *  Version 20.9
 *  - Python: rack.maps, rack.vpr, rack.pseudorhi
 *  - InputPrefix/OutputPrefix check, better matching for SVG path pruning
 *
 *  Version 19
 *  - Simplified tree path element handling (including lookup table)
 *  Version 19.0
 *  - Simple JavaScript coordinate monitor with --gCoord
 *  Release 19.0.1
 *  - JavaScript: experimental Base64 data
 *  Version 19.1
 *  - Experimental JavaScript data value monitor with --gData (server-based support only)
 *  Release 19.1.0
 *  - JavaScript: --gData data.png bug fix
 *  Release 19.1.1
 *  - JavaScript coord bug fix
 *  Release 19.1.2
 *  - Graphics: enhanced gCoord
 *  Release 19.1.3
 *  - Tree::prependChild(T)
 *  - Graphics: --gCoord MASK
 *  Release 19.1.4
 *  - Graphics: --gCoord (tilesize) --gLabel fixed
 *  Release 19.1.5
 *  - cExtract bbox: metadata fixed
 *  Release 19.1.6
 *  - cExtract bbox: 1px cropping error fixed
 *  Release 19.1.7
 *  - Type/TypeName separation
 *  - Units class
 *  Release 19.1.8
 *  - gRadarLabel, first version
 *  Version 19.2
 *  - gRadarLabel, final version
 *  - gPanel adjusted
 *  - CTEXT VERT alignment fixed
 *  Version 19.2.0
 *  - Python3 (.py) edits only
 *  Version 19.2.1
 *  - --sample: added automatic variable ${\<quantity\>_raw} to see values "under" undetect / nodata.
 *  Version 19.3
 *  --gData coordinate rounding fixed
 *  --histogram for signed short (still faulty)
 *  Version 19.3.0
 *  --gLinkImage outputPrefix removed
 *  --histogram for signed short
 *
 *  Version 18
 *  - SVG basic command set completed
 *  - Palette retrieval with secondary quantity names, for example "TH" or "DBZH" are mapped to "DBZ".
 *  Release 18.0.1
 *  - Fixed --quantityConf, now finds quantity also by variant (like "DBZ" from "DBZHC")
 *  - Modification in --pPseudoRhi: array size as single parameter, distance range as metres
 *  Version 18.1
 *  - Revised --pPseudoRhi
 *  Version 18.2
 *  - Revised --pPseudoRhi
 *  Release 18.2.1
 *  - Separate StringWrapper, experimental Converter
 *  Version 18.3
 *  - Fixed HTML HEAD bug
 *  - Simplified XML getHeaderObject, ensureStyle
 *  Release 18.3.1
 *  - Rename EnumDict -> Enum
 *
 *  Version 17
 *  - Revised XML/HTML/SVG CSS classes
 *  Version 17.0
 *  - Fixed SVG legend image panel path
 *  Vesion 17.1
 *  - SVG clip_path
 *  Release 17.1.1
 *  - Fixed GeoFrame numeric EPSG
 *  Version 17.2
 *  - SVG mask
 *  Version 17.3
 *  - XML attributes as std::map
 *
 *  Version 16
 *  - Python UI export (experimental)
 *  Version 16.0
 *  - Serializer
 *  Version 16.1
 *  - Small changes in FilePath
 *  Version 16.2
 *  - Outline for Zarr support
 *  Version 16.3
 *  - Revised select and encoding (exposing true param list)
 *  Release 16.3.1
 *  - Quay.io refresh
 *  Version 16.4
 *  - cCreateTile: Fixed metadata update
 *  Version 16.5
 *  - Fixed DopplerReproject memory bug
 *  Version 16.6
 *  - SVG graphics tuning: Polar-Grid/Sector/Scope
 *  Version 16.7
 *  - SVG graphics refactoring
 *  Release 16.7.1
 *  - SVG graphics gAlign INSIDE|OUTSIDE
 *  Version 16.8
 *  - Separated UtilsXML from XML
 *  Release 16.8.1
 *  - SVG overall image border (CSS class BORDER)
 *  Release 16.8.2
 *  - Separate map tools
 *  Version 16.9
 *  - Strict compliance in conventions ODIM_H5/2_2 ... ODIM_H5/2_4
 *
 *  Version 15
 *  - SVG alignment complete: gTitle, gGroupTitle, gLayout, gAnchor, gAlign
 *  Version 15.1
 *  - SVG: new files TreeElemUtils, graphics-radar
 *  Version 15.2
 *  - SVG: gPolarGrid, gPolarSector, gPolarScope
 *  Version 15.3
 *  - SVG: continued
 *  - format (text dump) ${path} ${dataset} ${data}
 *  Version 15.4
 *  - File list (.lst, .vol) read; appends program directly (with .lst)
 *  Version 15.4.1
 *  - File list bug fix (SCAN->PVOL)
 *
 *  Version 14
 *  Version 14.0.0 (beta)
 *  - Revised SVG Layout
 *  Version 14.0.1 (beta)
 *  - Revised SVG Layout
 *  Version 14.0.2 (beta)
 *  - Completing new SVG Layout
 *  Version 14.0.3 (beta)
 *  - Fix: prodpar=elangle for product=PPI
 *  Version 14.1
 *  - Fix: cCreateTile source/NOD reset
 *  Version 14.3
 *  - Almost perfect SVG logic, still --gGroupId problem
 *  Version 14.4
 *  - SCAN: copy /how attributes to /dataset1/how to support PVOL creation
 *
 *  Version 13
 *  - andre::ChaffOp
 *  Release 13.1
 *  - Radar BEAM static coeff
 *  - Typo fix: MINIMUM explanation
 *  Release 13.2
 *  - Revised cExtract field handling, float type as default
 *  Release 13.3
 *  - ProductBase::completeEncoding(odim, encoding) -> odim.completeEncoding(encoding)
 *  - FuzzyDetectorOp, DualPolBioMetOp: dbzParam is a range (needed for birds)
 *  Release 13.4
 *  - CappiOp height
 *  Release 13.5
 *  - FuzzyDetectorOp, DualPolBioMetOp: local functor bank
 *  Release 13.6
 *  - andre::AltitudeOp
 *  Release 13.7
 *  - drain::BinaryThresholdFunctor: threshold is a span, inside which no thresholding.
 *  Release 13.8
 *  - Minor changes (UniCloner -> LocalCloner)
 *  Release 13.9
 *  - Bug fixes, also help revisited
 *  Release 13.91
 *  - Bug fixes: palette comment, palette key stored
 *  Release 13.92
 *  - Revised XML::handleType(), XML Elem specialization (SVG)
 *
 *  Version 12
 *  - Revised QuantityMap, allowing retrieve("DBZXP")
 *  Release 12.1
 *  - StringTools: extractPrefix (common leading part)
 *  - Image memory area fix prefixed hex string
 *  - Fix: TreeSVG translate (extra parentheses)
 *  - cMethod: added MINMAX
 *  Version 12.2
 *  - Revised QuantityMap, cfRadial descriptions appear in variables and metadata (GeoTIFF)
 *  Version 12.3
 *  - Added: INPUT_ERROR check for --cCreateTile
 *  - Added: --stopOnError, revised --errorFlags
 *  Version 12.4
 *  - Fix: PaletteOp get(), predefined cached palette
 *  Version 12.5
 *  - Input list read with \<file\>.lst
 *  Release 12.5.1
 *  - Fix: cExtract WEIGHT image pointers
 *  Release 12.5.2-3
 *  - Fix: cExtract WEIGHT nodata value for QIND
 *  Version 12.6
 *  - New selector: --selectObject (esp. for rain rate, POLAR or POLAR,PRODUCT)
 *  Release 12.6.1
 *  - Path prefix: omit if starts with / or ./
 *  Release 12.6.2
 *  - AnDRe data selectors: removed selector-specific (max) count=1
 *  Version 12.7
 *  - Automatic Palette reduction to match legend.
 *  - Alias --paletteDefault, -P  for --palette "default"
 *  - gGroupTile reference overwrite fixed
 *  Release 12.7.1
 *  - SVG --outputConf svg:paths=PREFIX adds explicit prefix "./" to relative paths (enabling colons ':' in path/filenames)
 *  Version 12.8
 *  - BirdOp and InsectOp redesigned under FuzzyDualPolOp
 *  Version 12.9
 *  - BirdOp and InsectOp with brightness adjustment (gamma correction)
 *  Release 12.91
 *  - Fixed BirdOp and InsectOp bug
 *  Release 12.92
 *  - NonMet palette color (lighter orange)
 *  Release 12.93
 *  - better XML entity (special chars) support, started revising StringTool::replace()
 *  Release 12.94
 *  - revised StringTool::replace()
 *
 *
 *  Version 11
 *  - Help supports "see also", linking related commands.
 *  - Initial SLD palette
 *  Release 11.1
 *  - Recycling ctext as a multi-purpose string attribute, requires redefining isSingular()
 *  - SLD details (type="")
 *  Release 11.2
 *  - TreeUtilsHTML, isSingular(), isExplicit() adjusted
 *  Release 11.3
 *  - Fixed/revised support of transparency in palette values
 *  - GeoTiff: float/double type; explicit --encoding recommended with nodata= and undetect
 *  Release 11.4
 *  - EchoTop dataSelector: prf=ANY
 *  - Clear --select after --outputFile (?)
 *  Release 11.6
 *  - Fixed composite tile storage type bug (S = uint16)
 *  Release 11.7
 *  - Fixed accumulation encoding (automatic undetect/nodata)
 *  Release 11.8
 *  - Fixed accumulation empty selection skipping
 *  Release 11.9
 *  - Fixed DopplerReproject memory bug
 *
 *  Version 10.7
 *   - gPanel TECH
 *   - SVG transformations (translate, scale, skew, matrix)
 *  Release 10.7.1
 *   - cEchoTop ReferenceMap short key bug (type=C)
 *
 *  Version 10.6
 *   - gFontSize, gBoxSizes, gInclude,
 *  Release 10.6.1
 *   - Fixed projstr EPSG bug
 *
 *  Version 10.5
 *   - completed SVG titles
 *
 *  Version 10.4
 *   - SVG titles IMAGETITLE, GROUPTITLE, MAINTITLE
 *  Release 10.4.1
 *   - hasChild(const T & key) -> getKey(...) experiments without success
 *
 *  Version 10.3
 *   - XML refactoring, separated utilities
 *
 *  Version 10.2.2
 *   - Graphics/XML: XML de-templating

 *  Version 10.2.1
 *   - Graphics/XML-SVG: CSS style refactoring
 *
 *  Version 10.2
 *   - Graphics/SVG-alignment: FILL - stretching element.
 *
 *   Version 10.1.2
 *   - Graphics/SVG-alignment: FILL - stretching element.
 *
 *   Version 10.1.1
 *   - Graphics/SVG-alignment: const axis HorzAlign and VertAlign
 *
 *   Version 10.1
 *   - Graphics/SVG-alignment: streamlined fixed/flipping HORZ/VERT anchor
 *   - Graphics: --gLayout HORZ,INCR , --gPanelTest \<TITLE\> (hidden)
 *
 *   Version 10.0.1
 *   - Graphics: --gLinkImage, ( --gRadarSectors )
 *
 *   Version 10.0
 *   - what:prodpar pruned: only explicit argument(s), from cmd line
 *   - experimental graphics section: --gLinkImage, --gRadarSectors
 *
 *   Version 9.3.1
 *   - odim (version command): added "KILOMETERS"
 *   - added Proj4 version check with #if for proj_context_clone()
 *
 *   Version 9.3
 *   - pCappi: Pseudo CAPPI as default (weightMin==-1 < 0 )
 *
 *   Version 9.2.3
 *   - VariableFormatterODIM: bypassed formatPlace() to support numeric formatting like "%04.1f"
 *
 *   Version 9.2.2
 *   - TextStyle: VT100 separately
 *
 *   Version 9.2.1
 *   - CmdOutputFile: revised metadata statusMap: combines global and local
 *
 *   Version 9.2
 *   - Compositing: exact (native) input BBOX
 *
 *   Version 9.1
 *   - Compositing: revised count handling for QIND
 *   - RackContext::findImage(): keep ctx.selector intact
 *
 *   Version 9.0
 *   - DataSelector: quantity selection streamlined DBZH/QIND, /QIND
 *   - EchoTop: new version, renamed EchoTopOld -> EchoTopOld
 *   - Metadata: BBOX_data and SIZE_data changed to BBOX_input and SIZE_input
 *
 *   Version 8.9.6
 *   - EchoTop2 sliding window
 *   - Fixed bugs in --cExtract crop parameter, and changed DATA to INPUT (OVERLAP prevailing)
 *   - Revised --select quantity=... quality handling (QIND for dataset, and /QIND for quantity-specific)
 *
 *   Version 8.9.5
 *   - Added KDP, PHIDP and HCLASS to QuantityMap (--quantityConf)
 *   - Contained bugs in --cExtract crop parameter, appearing (only) with some --cMethod options.
 *
 *   Version 8.9.4
 *   - select: added (highPRF == 0) for prf==SINGLE testing
 *
 *   Version 8.9.3
 *   - pEchoTop2: zero weights switch interpolation to extrapolation
 *
 *   Version 8.9.2
 *   - Changed syntax: --store intermediate=...  to --store INTERMEDIATE etc.
 *
 *   Version 8.9.1
 *   - Fixed --cExtract crop=bbox parameter, also added cropping options DATA and OVERLAP
 *
 *   Version 8.9
 *   - Revised --cExtract syntax: 'dwcs' syntax completed with alternative 'DATA:WEIGHT:COUNT:DEVIATION' syntax, also sequential --encoding supported
 *
 *   Version 8.8
 *   - Revised, simplified Command class hierarchy.
 *
 *   Version 8.7.6
 *   - Fixed date & time formatting for GDAL variables, eg.  --format '{"nominal-time", "${what:date|%Y/%m/%d} ${what:time|%H:%M} UTC"}'
 *
 *   Version 8.7.5
 *   - Added support for GDAL variables, issued like --/what:GDAL:\<key\>=\<value\> or --format '{"key", 12.345,"key2", "value"}'
 *
 *   Version 8.7.4
 *   - Fix: Added support of (double) hyphen matching in scripts (--palette "" and --format "\"something\"")
 *
 *   Version 8.7.3
 *   - Fix: Composite extract (internal variables)
 *
 *   Version 8.7.2
 *   - Fix: SourceODIM
 *   - Fix: VariableT<>::operator==(const char *s)
 *
 *   Version 8.7.1
 *   - Variable comparisons
 *
 *   Version 8.7
 *   - Extensive documentation for drain::VariableT - drain::Variable, drain::FlexibleVariable and drain::Reference .
 *   - Fixed (Flexible)Variable assignment bug
 *   - DRAIN_TYPENAME(type) macro
 *
 *   Version 8.6.1
 *   - Added special arg \c 'empty' for \c --delete , as other \c --delete commands may leave empty data groups
 *   - Fixed basedir creation of html output
 *
 *   Version 8.6
 *   - pEchoTop2
 *
 *   Version 8.5
 *   - Redesigned (separated) VariableBase and VariableInitialiser
 *   - Logger ctr with variadic parameters
 *
 *   Version 8.4.1
 *   - Drain core classes directly at /drain
 *   - Refactored Variable, Reference and FlexibleVariable
 *   - #ifndef NDEBUG applied (from \<cassert\> )
 *
 *   Version 8.4
 *   - Revised Variable, Reference and FlexibleVariable
 *   - Tentative ODIM version switch support
 *   - EchoTop2
 *
 *   Version 8.3.1
 *   --outputConf tif:  <- default compliancy=EPSG:STRICT
 *
 *   Version 8.3.1
 *   Version 8.3
 *   -- SVG title formatting, like ${what:starttime|:2:4}
 *
 *   Version 8.2.2
 *   -- CodeCheck: (self-assignment) cert-oop54-cpp
 *
 *   Version 8.2.1
 *   -- SVG title formatting, like ${what:starttime|:2:4}
 *   -- pCappi back to PRF any
 *
 *   Version 8.2
 *   -- output variable formatting: 2.7182818... -> ${e|%4.2f} ${e|%06.2f} ${e|:6:2}
 *   -- HTML output
 *
 *   Version 8.17
 *   -- enhanced SVG output
 *
 *   Version 8.16.1
 *   -- Fixed /what:EPSG -> /where:EPSG
 *
 *   Version 8.16
 *   -- enhanced SVG output
 *   -- nonstandard /how:EPSG -> /where:EPSG
 *
 *   Version 8.15
 *   -- SVG output by extension (.svg).
 *
 *   Version 8.14
 *   -- QuantityMatcher: period '.' added to regExp-recognising-regExp:  "^.?*[]()$"
 *
 *   Version 8.13
 *   -- Streamlined XML/SVG/HTML classes
 *
 *   Version 8.13
 *   -- Fixed SegmentProber POLAR bug
 *
 *   Version 8.12
 *   -- SVG output panel: --outputConf svg[:\<params\>] --outputFile \<basename\>.svg
 *
 *   Version 8.11
 *   -- Fixed SVG GROUP bug
 *
 *   Version 8.1
 *   -- Program output tracking
 *   -- SVG, XML development
 *
 *   Version 8.0
 *   -- Revised quantity selection: list of strings/regExps.
 *
 *   Version 7.9
 *   -- Palette aliases, like DBZH->DBZ, DBHV->DBZ, TH->DBZ, TV-> ...
 *   -- Fixed PGM 16bit read/write bugs
 *   -- DataSelector supports list and regexp: --selectQuantity 'DBZH,DBZV,TH,^DBZH.*$'
 *
 *   Version 7.83
 *   -- Revised ODIMElement, ODIMElementMatcher, DataSelector, QuantitySelector
 *
 *   Version 7.81
 *   -- Further revised/simplified DataSelector
 *
 *   Version 7.8
 *   -- Revised DataSelector: #selectPaths()
 *   -- New functionality: selective read --inputSelect
 *   -- Log: adjustable sublevels: accept(LOG_DEBUG)(...) , fail(LOG_INFO)(...)
 *   -- Revised definitions: Variable, ReferenceVariable, FlexibleVariable
 *   -- Image processing: keys instead of numeric indices
 *   -- Check rscale, nbins, nrays in compositing
 *
 *   Version 7.79
 *   -- DistanceTransform: literal keywords: "4-CONNECTED", "8-CONNECTED", "16-CONNECTED",

 *   Version 7.78
 *   -- Logger: added op(), enabling log(level)(args...)
 *   -- Palette: fixed file search
 *   -- Input: adjustable error level
 *
 *   Version 7.77
 *   -- Logger arg order
 *   -- Fixed conversion bug
 *
 *   Version 7.76
 *   -- Bug fix: QualityCombiner
 *
 *   Version 7.75
 *   -- Revised AnDRe class code assignment
 *
 *   Version 7.74
 *   Version 7.73
 *   -- Palette tuning
 *
 *   Version 7.73
 *   -- Revised drain::Path design (variadic templates)
 *
 *   Version 7.71
 *   -- Revised DotGraph output
 *   -- Revised & fixed combining of input quality fields
 *
 *
 *   Version 7.7
 *   -- Revised & fixed combining of input quality fields
 *
 *   Version 7.62
 *   -- Default palettes for the most common quantities (DBZH, VRAD, ...) are included directly as C++ code, from ./palette
 *
 *   Version 7.61
 *   -- Bug fix: qualityCombiner
 *
 *   Version 7.6
 *   -- Palette supports initializer_list
 *
 *   Version 7.53
 *   -- cBoxTest uses AEQD as default projection
 *
 *   Version 7.52
 *   -- Added Cropping BBOX parameter to --cExtract
 *   -- Fixed cCreateTile (clear composite)
 *
 *   Version 7.51
 *   -- More support for EPSG in saving composites in GeoTIFF.
 *
 *   Version 7.5
 *   -- Revised build.sh and make.sh
 *
 *   Version 7.41
 *   -- Image processing result quantity: ${what:quantity}|${cmdKey}(${cmdArgs} (esp. for iResize & palette)
 *   -- Proj 7 compatibility
 *
 *   Version 7.4
 *   -- Proj 6.3.1
 *
 *   Version 7.32
 *   -- Extended EPSG handling for selected codes (now 3067)
 *
 *   Version 7.31
 *   -- Revised EPSG vs Proj.4 projstr handling
 *   -- Revised TIFFTAG_IMAGEDESCRIPTION, example: COMP:DBZH:PCAPPI(1500,true,1,0,WAVG:1:8:-40):elangles(0.3,0.7,1.5,3,5,9,2,7,11,15,25,45,0.4)
 *
 *   Version 7.3
 *   -- GeoTIFF EPSG support: plainEPSG output option
 *   -- GeoTIFF EPSG:3067 support
 *
 *   Version 7.22
 *   -- Changed --iResize adjusts ODIM (rscale, startaz, ...)
 *
 *   Version 7.21
 *   -- Changed --iResize encoding quantity syntax
 *   -- Fixed --iResize path selector
 *
 *   Version 7.20
 *   -- Fixed scripted volume append bug
 *
 *   Version 7.2
 *   -- Fixed --convert
 *
 *   Version 7.1
 *   -- Separate JSONtree class removed
 *   -- execFile JSON fix
 *
 *   Version 7.0
 *   -- Revised JSON classes
 *   -- execFile JSON support
 *
 *   Version 6.83
 *   -- Revised Flagger/Flags design with  enum support
 *   -- dualPRF selector redesigned
 *
 *
 *   Version 6.82
 *   -- Checks unknown single char instructions, ie. other than [, /, or ] .
 *
 *   Version 6.81
 *   Version 6.8
 *   -- DataSelector: added order: MIN|MAX:DATA|ELANGLE|TIME
 *
 *   Version 6.7
 *   -- Bug fix: cReset
 *
 *   Version 6.6
 *   -- Thread support for / small / commands /
 *
 *   Version 6.51
 *   -- Strip single and double quotes in scripting
 *   -- Added inputFileBasename to status
 *
 *   Version 6.5
 *   -- More GeoTiff resiliency in metadata errors
 *   -- Caster support for std::vector suppressed (resizing may change pointer address)
 *
 *   Version 6.49
 *   -- Bug fix: H5Aread / variable-length strings
 *
 *   Version 6.48
 *   -- aGapFill to use low-quality instead of 'nodata' (which required aRemover )
 *   -- aGapFillRec fix
 *   -- Bug fix: Frame2D template parameter
 *
 *   Version 6.47
 *   -- Bug fix: handling empty geoTiff compression parameter
 *
 *   Version 6.46
 *   -- Bug fix: recognition of Metric coords (ie. large values) based on any coord exceeding.
 *
 *   Version 6.45
 *   -- Added "pseudo" region to pCappi
 *   -- Bug fix: command section bug affecting --help
 *   -- Bug fix: Histogram resize/rescale
 *
 *   Version 6.44
 *   -- aCCor also writes TH-DBHZ as quantity "TH_DBZH"
 *
 *   Version 6.43
 *   -- Bug fix: PGM 16 bit write
 *   -- Developed further: file extension support
 *
 *   Version 6.42
 *   -- TIFF & GeoTIFF re-organized
 *
 *   Version 6.41
 *   -- Logger field width, precision
 *   -- StringBuilder, StreamBuilder
 *   -- Bug fix: PaletteOp precision
 *
 *   Version 6.4
 *   -- Data Selector: dualPRF
 *
 *   Version 6.35
 *   -- CAPPI: from polynomial to Gaussian beam modelling
 *
 *   Version 6.34
 *   -- Bug fix: Hi5 read string
 *
 *   Version 6.33
 *   -- Bug fix: ctx.statusFlags DATA_ERROR cleared upon new file read
 *
 *   Version 6.32
 *   -- select elangleMin,elangleMax removed
 *
 *
 *   Version 6.31
 *   -- Status formatting
 *
 *   Version 6.30
 *   -- Redesign: Logger calls with variadic templates
 *   -- Accumulator detached from AccumulationMethod
 *
 *
 *   Version 6.29
 *   -- paletteRefine can (and should) be given before applying \c --palette.
 *
 *   Version 6.26
 *   -- Added VRAD-VRADH flexibility to Doppler products
 *
 *   Version 6.25
 *   -- Image geometry accepts (area, channels, alphachannels)
 *   -- Palette cmd preserves alpha channel (by copying it)
 *
 *   Version 6.24
 *   -- Restored --execScript (yet not often needed)
 *   -- Bug fix in CommandInstaller, cmd section assignment -> logical OR

 *   Version 6.23
 *   -- Bug fix in where:lat, where:lon (originated from SmartMapTools)
 *
 *   Version 6.22
 *   -- Bug fix in --cBBox and --cProj order problem
 *
 *   Version 6.21
 *   -- how:angles listed in Cartesian products (ODIM 2.3), also in polar products.
 *   -- fixed VRAD/VRADH problem in pDopplerAvg
 *
 *   Version 6.2
 *   -- Revised logic in selecting (quality) data for image processing operators( -h imageOps )
 *
 *   Version 6.0
 *   -- Revised program core (drain::CommandBank, drain::Program, drain::Script)
 *   -- Parallel processing by OpenMP, introducing '[' and ']' on command line
 *   -- Revised anomaly detection and removal
 *   -- Migration to C++11 standard started
 *
 *   Version 5.63
 *   - --setODIM: support indexed search, like: --/dataset1:5/data3/what:quanity=DBZH
 *
 *   Version 5.62
 *   - Sample command: iRange,jRange =>  i,j to support sampling a single position
 *   - PGM comment override option
 *
 *   Version 5.61
 *   - More support for ODIM 2.3: what:source WIGOS
 *
 *   Version 5.6
 *   - Initial tests for parallel computation (openmp)
 *   - ReferenceMap supports copying references, if a common struct applied
 *
 *   Version 5.5
 *   - IDE update (Eclipse Embedded C/C++ plugin)
 *   - $CCFLAGS and $LDFLAGS redesigned in configure.sh and build.sh
 *
 *   Version 5.45
 *   - Output format confs generalized: --outputConf (replaced --outputTiffConf)
 *   - Plain numeric EPSG codes recognized in --cProj (value) , some (4236, 3067) also predefined for portability
 *   - GeoFrame refactored (Metric => Native)
 *
 *   Version 5.44
 *   - GeoTIFF: Compression added, with new --outputTiffConf  \<tilewidth\>,\<tileheight\>,\<compression\>
 *   - Recognition of metric bbox in --cBBox
 *
 *   Version 5.43
 *   - Append sweeps: accept --inputPrefix
 *
 *   Version 5.42
 *   - ODIM Validator
 *
 *   Version 5.4
 *   - geometry.{width,height} replaces {nbins,nrays} in PolarODIM and {xsize,ysize} in CartesianODIM
 *   - EncodingODIM uses ValueScaling as base class
 *
 *   Version 5.31
 *   - Source NOD in tiled compositing
 *   - BBOX vector output (where::BBOX was through string conv)
 *   - GeoTIFF output: GDAL metadata
 *
 *   Version 5.29
 *   - Distance transforms using dynamic DistanceElement's
 *   - FillArray bug
 *
 *   Version 5.28
 *   - Sweep indexing also by timestamp
 *
 *   Version 5.08
 *   - Palette read (JSON and TXT)
 *
 *   Version 5.07
 *   - Log msg of NOTE and INFO simplified
 *   - Image selection fixed
 *
 *   Version 5.06
 *   - JSON palette support
 *   - bool Variable read and write for true/false as well (not only zero/nonzero)
 *
 *   Version 5.05
 *  - Data Selector path RegExp deprecation
 *  - JSON outputs
 *
 *
 *  Todo:
 *  - clear proj def in  accumula
 */

namespace rack {

/*!  Main program - renamed to facilitate calls from outside, esp. JNI calls.
 *   The standard main() will call this directly.
 */
int process(int argc, const char **argv);

} // rack::



#endif

// Rack
