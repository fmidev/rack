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
//#include <stddef.h>


#include <string>

#include <drain/prog/Command.h>
#include <drain/prog/CommandInstaller.h>
#include <drain/prog/CommandBank.h>
#include <drain/util/FunctorBank.h>

#include "resources.h"
#include "radar/Geometry.h"
#include "test.h"

namespace rack {




/*
template <class C=drain::Command>
class ScienceCmdWrapper : public drain::CommandWrapper<C,0, ScienceSection> {
public:

	ScienceCmdWrapper(char alias = 0): drain::CommandWrapper<C,0,ScienceSection>(alias) {};

	//ImageCmdWrapper(const std::string & name, char alias = 0): drain::CommandWrapper<C,0,RACK_SEC_IMG>(name, alias) {};

};
*/

struct TestSection : public drain::CommandSection {

	inline
	TestSection(): CommandSection("tests"){
	};

};


class CmdTestSelect : public drain::BasicCommand {

public:

	inline
	CmdTestSelect() : drain::BasicCommand(__FUNCTION__, "Test..."){};

	void exec() const {
		RackContext & ctx = getContext<RackContext>();
		drain::Logger mout(ctx.log, __FUNCTION__, getName());

		Hi5Tree & src = ctx.getHi5(Hdf5Context::CURRENT);

		DataSelector selector(ctx.select);

		ODIMPathList paths;
		selector.getPaths(src, paths);

		for (const ODIMPath & path: paths){
			std::cout << path << '\n';
		}

		exit(0);


	}



};


class CmdTestTree : public drain::SimpleCommand<std::string> {

public:

	CmdTestTree() : drain::SimpleCommand<std::string>(__FUNCTION__, "Dump XML track") {
		//getParameters().link("level", level = 5);
	}

	void exec() const {

		RackContext & ctx = getContext<RackContext>();
		drain::Logger mout(ctx.log, __FUNCTION__, getName());

		Hi5Tree test;
		test["what"].data.attributes["object"] = "PVOL";
		test["what"].data.attributes["source"] = "FMI";
		test["how"].data.attributes["point"] = {25.0, 60.0};
		Hi5Tree & t = test["dataset1"]["data2"];
		t["data"].data.image.initialize(typeid(short), {500,360});
		t["what"].data.attributes["quantity"] = "DBZH";
		t["what"].data.attributes["gain"]     =  0.5;
		t["what"].data.attributes["offset"]   = -32.0;
		mout.experimental("Testing...");
		drain::TreeUtils::dataDumper(test, std::cout);
		drain::TreeUtils::dump(test, std::cout,  DataTools::treeToStream);

		mout.experimental("The following outputs should be equivalent");

		mout.note("[str][str]");
		drain::TreeUtils::dump(test["dataset1"]["data2"], std::cout,  DataTools::treeToStream);
		mout.note("[elem][elem])");
		drain::TreeUtils::dump(test[ODIMPathElem(ODIMPathElem::DATASET,1)][ODIMPathElem(ODIMPathElem::DATA,2)], std::cout,  DataTools::treeToStream);
		mout.note("[elem(str)][elem(str)])");
		drain::TreeUtils::dump(test[ODIMPathElem("dataset1")][ODIMPathElem("data2")], std::cout,  DataTools::treeToStream);

		mout.note("(str/str)");
		drain::TreeUtils::dump(test("dataset1/data2"), std::cout,  DataTools::treeToStream);
		mout.note("(path(str/str))");
		drain::TreeUtils::dump(test(ODIMPath("dataset1/data2")), std::cout,  DataTools::treeToStream);
		mout.note("(path(elem, elem))");
		drain::TreeUtils::dump(test(ODIMPath(ODIMPathElem(ODIMPathElem::DATASET,1), ODIMPathElem(ODIMPathElem::DATA,2))), std::cout,  DataTools::treeToStream);
		mout.note("(path(elem(str), elem(str)))");
		drain::TreeUtils::dump(test(ODIMPath(ODIMPathElem("dataset1"),ODIMPathElem("data2"))), std::cout,  DataTools::treeToStream);

	}
};

/** Creates 'volume' data artificial data.
 *  - The elevation angles are obtained as a parameter
 *  - The quantity and encoding are copied from ctx.targetEncoding (--encoding)
 *  - A functor, set with --functor (default: FuzzyBell,1500), is applied to the beam height [m] above the antenna to create "data" for the bins.
 *  - The sweeps (datasets) get increasing timestamps, sweepInterval (60) seconds apart, in the order of the elevation angles.
 *    The first sweep has the current time; it is also the nominal time of the volume.
 *
 *  By default, each 'sweep' contains only a single beam (nrays=1), by default consisting of (maximally) 500 bins (nbins).
 *  By default each bin is 500 m long (rscale).
 *
 *  If the trailing part of the 'beam' exceeds 15 kms height, it will be cut appropriately: the bin count is rounded
 *  up to nearest (larger) 10 bins. The exceeding bins are filled with 'nodata' marker.
 *
*/
class CmdCreateTestVolume : public drain::BasicCommand {

public:

	std::string elangles = "0.5:1:1.5";
	// std::string quantity = "DBZH";
	/// Functor applied if --functor has not been issued.
	static const std::string defaultFunctor;
	/// Time difference between consecutive sweeps [s]
	static const int sweepInterval = 60;
	/// Beam height limit [m] above the antenna
	double maxHeight = 15000.0;

	CmdCreateTestVolume() : drain::BasicCommand(__FUNCTION__, "Create single-beam 'volume' data. Use --encoding for quantity, type, gain, offset, nbins, nrays, rscale.") {
		getParameters().link("elangles", elangles, "list of elevation angles (deg), separated by ':'");
		// getParameters().link("quantity", quantity);
		getParameters().link("maxHeight", maxHeight, "m");
	}

	CmdCreateTestVolume(const CmdCreateTestVolume & cmd) : drain::BasicCommand(cmd) {
		getParameters().copyStruct(cmd.getParameters(), cmd, *this);
	}

	virtual
	void exec() const override {

		RackContext & ctx = getContext<RackContext>();
		drain::Logger mout(ctx.log, __FUNCTION__, getName());

		std::vector<double> elangles;
		drain::StringTools::split(this->elangles, elangles, ':');
		if (elangles.empty()){
			mout.warn(*this);
			mout.error("No elevation angles set");
			return;
		}

		// Functor: --functor (consumed), or the default
		const bool FUNCTOR_ISSUED = !ctx.functor.empty();
		const std::string functorSetup = FUNCTOR_ISSUED ? ctx.functor : defaultFunctor;
		ctx.functor.clear();

		drain::LocalCloner<drain::UnaryFunctor> localBank(drain::getFunctorBank());
		drain::UnaryFunctor *functorPtr = nullptr;
		try {
			functorPtr = & ctx.getFunctor(localBank, functorSetup);
		}
		catch (const std::exception & e){
			mout.error("Invalid functor '", functorSetup, "': ", e.what());
			return;
		}
		const drain::UnaryFunctor & functor = *functorPtr;
		mout.special(functorSetup, (FUNCTOR_ISSUED ? " (--functor) -> " : " (default) -> "), DRAIN_LOG(functor));

		// Defaults, overridden by --encoding (quantity, type, gain, offset, nbins, nrays, rscale,...)
		PolarODIM odim;
		odim.object   = "PVOL";
		odim.source   = "NOD:test";
		odim.quantity = "DBZH";
		odim.rscale   = 500.0;
		odim.setGeometry(500, 1);
		const time_t startTime = time(NULL);
		odim.setTime(drain::Time(startTime)); // nominal time of the volume = first sweep
		// Quantity-specific defaults and storage type/scaling, as in ProductBase.
		odim.completeEncoding(ctx.targetEncoding);
		// Geometry (nbins, nrays, rscale): not handled by completeEncoding(), but supported as in RadarAccumulator::setTargetEncoding().
		odim.addShortKeys();
		odim.updateValues(ctx.targetEncoding);
		ctx.targetEncoding.clear(); // consume
		odim.setSpecials();
		mout.info("encoding: ", EncodingODIM(odim));

		if ((odim.area.width <= 0) || (odim.area.height <= 0) || (odim.rscale <= 0.0)){
			mout.warn(EncodingODIM(odim));
			mout.error("nbins, nrays and rscale must be positive");
			return;
		}
		const int nbins = odim.area.width;
		const int nrays = odim.area.height;

		typedef drain::typeLimiter<double> Limiter;
		const Limiter::value_t limit = drain::Type::call<Limiter>(odim.type);

		Hi5Tree & dst = ctx.getHi5(RackContext::CURRENT|RackContext::POLAR|RackContext::INPUT);
		dst.clear(); // a new volume

		int index = 0;
		for (const double & e: elangles){

			const double eta = e * drain::DEG2RAD;

			// Bin count: up to the first bin exceeding maxHeight, rounded up to next 10 bins.
			int nbinsBeam = nbins;
			for (int i = 0; i < nbins; ++i){
				if (Geometry::heightFromEtaGround(eta, odim.getBinDistance(i)) > maxHeight){
					nbinsBeam = std::min(nbins, 10*((i + 9)/10));
					break;
				}
			}
			nbinsBeam = std::max(nbinsBeam, 1);

			// Scope: destructors update /dataset<n>/what, where, how from the ODIM
			{
				DataSet<PolarDst> dstProduct(dst[Hi5Tree::path_elem_t(Hi5Tree::path_elem_t::DATASET,++index)]);

				Data<PolarDst> & data = dstProduct.getData(odim.quantity);
				data.odim.updateFromMap(odim);
				data.odim.quantity = odim.quantity;
				data.odim.elangle  = e;
				data.odim.product  = "SCAN";

				// Timestamp of this sweep: increasing, as it is used for identifying data when read. Single beam: end = start.
				const drain::Time sweepTime(startTime + static_cast<time_t>((index-1) * sweepInterval));
				data.odim.startdate = sweepTime.str(ODIM::dateformat);
				data.odim.starttime = sweepTime.str(ODIM::timeformat);
				data.odim.enddate   = data.odim.startdate;
				data.odim.endtime   = data.odim.starttime;
				data.copyEncoding(odim);
				data.setGeometry(nbinsBeam, nrays);

				for (int i = 0; i < nbinsBeam; ++i){
					const double h = Geometry::heightFromEtaGround(eta, data.odim.getBinDistance(i));
					double code = data.odim.nodata;
					if (h <= maxHeight){
						const double y = functor(h);
						if (!std::isnan(y)){
							code = limit(data.odim.scaling.inv(y));
						}
					}
					for (int j = 0; j < nrays; ++j){
						data.data.put(i, j, code);
					}
				}
				mout.info("dataset", index, ": elangle=", e, " nbins=", nbinsBeam);
			}
		}

		// Root: /what, /where, /how
		ODIM::updateH5AttributeGroups<ODIMPathElem::ROOT>(odim, dst);
		DataTools::updateInternalAttributes(dst);

	}

};




const std::string CmdCreateTestVolume::defaultFunctor = "FuzzyBell,1500";

TestModule::TestModule(){ // : CommandSection("science"){

	//	#ifndef RACK_DEBUG...
	// ScienceCmdWrapper<>::setSectionTitle("science");
	// drain::Flagger::ivalue_t section = drain::Static::get<TestSection>().index;
	// drain::CommandBank & cmdBank = drain::getCommandBank();

	install<CmdTestTree>();     // .section = section;
	install<CmdTestSelect>();   // .section = section;
	install<CmdCreateTestVolume>();


	//drain::BeanRefCommand<FreezingLevel> freezingLevel(RainRateOp::freezingLevel);
	// cmdBank.addExternal(freezingLevel).section = section;

};


} // namespace rack

