#pragma once

#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
#include "DynamicEQ.h"
// These will improve the readability of the connection definition

#define getT(Idx) template get<Idx>()
#define connectT(Idx, target) template connect<Idx>(target)
#define getParameterT(Idx) template getParameter<Idx>()
#define setParameterT(Idx, value) template setParameter<Idx>(value)
#define setParameterWT(Idx, value) template setWrapParameter<Idx>(value)
using namespace scriptnode;
using namespace snex;
using namespace snex::Types;

namespace CloneWrapper_impl
{
// ==============================| Node & Parameter type declarations |==============================

template <int NV>
using DynamicEQ_t = wrap::data<project::DynamicEQ<NV>, 
                               data::external::filter<0>>;
DECLARE_PARAMETER_RANGE_SKEW(clone_cable_modRange, 
                             20., 
                             10000., 
                             0.5);

template <int NV>
using clone_cable_mod = parameter::from0To1<DynamicEQ_t<NV>, 
                                            5, 
                                            clone_cable_modRange>;

template <int NV>
using clone_cable_t = control::clone_cable<parameter::cloned<clone_cable_mod<NV>>, 
                                           duplilogic::spread>;

template <int NV>
using clone_forward_t = control::clone_forward<parameter::cloned<parameter::plain<DynamicEQ_t<NV>, 0>>>;

template <int NV>
using clone_forward4_t = control::clone_forward<parameter::cloned<parameter::plain<DynamicEQ_t<NV>, 1>>>;

template <int NV>
using clone_forward3_t = control::clone_forward<parameter::cloned<parameter::plain<DynamicEQ_t<NV>, 2>>>;

template <int NV>
using clone_forward2_t = control::clone_forward<parameter::cloned<parameter::plain<DynamicEQ_t<NV>, 3>>>;

template <int NV>
using clone_forward1_t = control::clone_forward<parameter::cloned<parameter::plain<DynamicEQ_t<NV>, 4>>>;

template <int NV>
using clone_child_t = container::chain<parameter::empty, 
                                       wrap::fix<2, DynamicEQ_t<NV>>>;
template <int NV>
using clone_t = wrap::fix_clonechain<clone_child_t<NV>, 16>;

namespace CloneWrapper_t_parameters
{
// Parameter list for CloneWrapper_impl::CloneWrapper_t --------------------------------------------

template <int NV>
using Threshold = parameter::plain<CloneWrapper_impl::clone_forward_t<NV>, 
                                   1>;
template <int NV>
using Ratio = parameter::plain<CloneWrapper_impl::clone_forward4_t<NV>, 
                               1>;
template <int NV>
using Attack = parameter::plain<CloneWrapper_impl::clone_forward3_t<NV>, 
                                1>;
template <int NV>
using Release = parameter::plain<CloneWrapper_impl::clone_forward2_t<NV>, 
                                 1>;
template <int NV>
using Smoothing = parameter::plain<CloneWrapper_impl::clone_forward1_t<NV>, 
                                   1>;
template <int NV>
using CloneWrapper_t_plist = parameter::list<Threshold<NV>, 
                                             Ratio<NV>, 
                                             Attack<NV>, 
                                             Release<NV>, 
                                             Smoothing<NV>>;
}

template <int NV>
using CloneWrapper_t_ = container::chain<CloneWrapper_t_parameters::CloneWrapper_t_plist<NV>, 
                                         wrap::fix<2, clone_cable_t<NV>>, 
                                         clone_forward_t<NV>, 
                                         clone_forward4_t<NV>, 
                                         clone_forward3_t<NV>, 
                                         clone_forward2_t<NV>, 
                                         clone_forward1_t<NV>, 
                                         clone_t<NV>>;

// =================================| Root node initialiser class |=================================

template <int NV> struct instance: public CloneWrapper_impl::CloneWrapper_t_<NV>
{
	
	struct metadata
	{
		static const int NumTables = 0;
		static const int NumSliderPacks = 0;
		static const int NumAudioFiles = 0;
		static const int NumFilters = 1;
		static const int NumDisplayBuffers = 0;
		
		SNEX_METADATA_ID(CloneWrapper);
		SNEX_METADATA_NUM_CHANNELS(2);
		SNEX_METADATA_ENCODED_PARAMETERS(84)
		{
			0x005B, 0x0000, 0x5400, 0x7268, 0x7365, 0x6F68, 0x646C, 0x0000, 
            0xC800, 0x00C2, 0x0000, 0x0000, 0x0000, 0x3E00, 0xAD83, 0x0040, 
            0x0000, 0x5B00, 0x0001, 0x0000, 0x6152, 0x6974, 0x006F, 0x0000, 
            0x3F80, 0x0000, 0x4200, 0x0000, 0x3F80, 0x0000, 0x3F80, 0x0000, 
            0x0000, 0x025B, 0x0000, 0x4100, 0x7474, 0x6361, 0x006B, 0x0000, 
            0x3F80, 0x0000, 0x4396, 0x0000, 0x3F80, 0x0000, 0x3F80, 0x0000, 
            0x0000, 0x035B, 0x0000, 0x5200, 0x6C65, 0x6165, 0x6573, 0x0000, 
            0x8000, 0x003F, 0x9600, 0x0043, 0x8000, 0x003F, 0x8000, 0x003F, 
            0x0000, 0x5B00, 0x0004, 0x0000, 0x6D53, 0x6F6F, 0x6874, 0x6E69, 
            0x0067, 0x0000, 0x0000, 0x0000, 0x3F80, 0x0000, 0x3F80, 0x0000, 
            0x3F80, 0x0000, 0x0000, 0x0000
		};
	};
	
	instance()
	{
		// Node References -------------------------------------------------------------------------
		
		auto& clone_cable = this->getT(0);      // CloneWrapper_impl::clone_cable_t<NV>
		auto& clone_forward = this->getT(1);    // CloneWrapper_impl::clone_forward_t<NV>
		auto& clone_forward4 = this->getT(2);   // CloneWrapper_impl::clone_forward4_t<NV>
		auto& clone_forward3 = this->getT(3);   // CloneWrapper_impl::clone_forward3_t<NV>
		auto& clone_forward2 = this->getT(4);   // CloneWrapper_impl::clone_forward2_t<NV>
		auto& clone_forward1 = this->getT(5);   // CloneWrapper_impl::clone_forward1_t<NV>
		auto& clone = this->getT(6);            // CloneWrapper_impl::clone_t<NV>            // CloneWrapper_impl::clone_child_t<NV>
		auto DynamicEQ = this->getT(6).getT(0); // CloneWrapper_impl::DynamicEQ_t<NV>
		
		// Parameter Connections -------------------------------------------------------------------
		
		this->getParameterT(0).connectT(0, clone_forward); // Threshold -> clone_forward::Value
		
		this->getParameterT(1).connectT(0, clone_forward4); // Ratio -> clone_forward4::Value
		
		this->getParameterT(2).connectT(0, clone_forward3); // Attack -> clone_forward3::Value
		
		this->getParameterT(3).connectT(0, clone_forward2); // Release -> clone_forward2::Value
		
		this->getParameterT(4).connectT(0, clone_forward1); // Smoothing -> clone_forward1::Value
		
		// Modulation Connections ------------------------------------------------------------------
		
		clone_cable.getWrappedObject().getParameter().connectT(0, DynamicEQ);    // clone_cable -> DynamicEQ::Frequency
		clone_forward.getWrappedObject().getParameter().connectT(0, DynamicEQ);  // clone_forward -> DynamicEQ::Threshold
		clone_forward4.getWrappedObject().getParameter().connectT(0, DynamicEQ); // clone_forward4 -> DynamicEQ::Ratio
		clone_forward3.getWrappedObject().getParameter().connectT(0, DynamicEQ); // clone_forward3 -> DynamicEQ::Attack
		clone_forward2.getWrappedObject().getParameter().connectT(0, DynamicEQ); // clone_forward2 -> DynamicEQ::Release
		clone_forward1.getWrappedObject().getParameter().connectT(0, DynamicEQ); // clone_forward1 -> DynamicEQ::Smoothing
		
		// Default Values --------------------------------------------------------------------------
		
		;                                 // clone_cable::NumClones is deactivated
		clone_cable.setParameterT(1, 1.); // control::clone_cable::Value
		clone_cable.setParameterT(2, 0.); // control::clone_cable::Gamma
		
		clone_forward.setParameterT(0, 16.); // control::clone_forward::NumClones
		;                                    // clone_forward::Value is automated
		
		clone_forward4.setParameterT(0, 16.); // control::clone_forward::NumClones
		;                                     // clone_forward4::Value is automated
		
		clone_forward3.setParameterT(0, 16.); // control::clone_forward::NumClones
		;                                     // clone_forward3::Value is automated
		
		clone_forward2.setParameterT(0, 16.); // control::clone_forward::NumClones
		;                                     // clone_forward2::Value is automated
		
		clone_forward1.setParameterT(0, 16.); // control::clone_forward::NumClones
		;                                     // clone_forward1::Value is automated
		
		clone.setParameterT(0, 16.); // container::clone::NumClones
		clone.setParameterT(1, 0.);  // container::clone::SplitSignal
		
		; // DynamicEQ::Threshold is automated
		; // DynamicEQ::Ratio is automated
		; // DynamicEQ::Attack is automated
		; // DynamicEQ::Release is automated
		; // DynamicEQ::Smoothing is automated
		; // DynamicEQ::Frequency is automated
		
		this->setParameterT(0, 0.);
		this->setParameterT(1, 1.);
		this->setParameterT(2, 1.);
		this->setParameterT(3, 1.);
		this->setParameterT(4, 1.);
		this->setExternalData({}, -1);
	}
	~instance() override
	{
		// Cleanup external data references --------------------------------------------------------
		
		this->setExternalData({}, -1);
	}
	
	static constexpr bool isPolyphonic() { return NV > 1; };
	
	static constexpr bool isProcessingHiseEvent() { return true; };
	
	static constexpr bool hasTail() { return true; };
	
	static constexpr bool isSuspendedOnSilence() { return false; };
	
	void setExternalData(const ExternalData& b, int index)
	{
		// External Data Connections ---------------------------------------------------------------
		
		this->getT(6).getT(0).setExternalData(b, index); // CloneWrapper_impl::DynamicEQ_t<NV>
	}
};
}

#undef getT
#undef connectT
#undef setParameterT
#undef setParameterWT
#undef getParameterT
// ======================================| Public Definition |======================================

namespace project
{
// polyphonic template declaration

template <int NV>
using CloneWrapper = wrap::node<CloneWrapper_impl::instance<NV>>;
}


