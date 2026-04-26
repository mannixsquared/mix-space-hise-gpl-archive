#pragma once

// These will improve the readability of the connection definition

#define getT(Idx) template get<Idx>()
#define connectT(Idx, target) template connect<Idx>(target)
#define getParameterT(Idx) template getParameter<Idx>()
#define setParameterT(Idx, value) template setParameter<Idx>(value)
#define setParameterWT(Idx, value) template setWrapParameter<Idx>(value)
using namespace scriptnode;
using namespace snex;
using namespace snex::Types;

namespace DynamicEQ_impl
{
// ==============================| Node & Parameter type declarations |==============================

template <int NV>
using svf_eq_t = wrap::data<filters::svf_eq<NV>, 
                            data::external::filter<0>>;

DECLARE_PARAMETER_RANGE_INV(comp_modRange, 
                            -18., 
                            9.99201e-16);

template <int NV>
using comp_mod = parameter::from0To1_inv<svf_eq_t<NV>, 
                                         2, 
                                         comp_modRange>;

template <int NV>
using comp_t = wrap::mod<comp_mod<NV>, 
                         wrap::no_data<dynamics::comp>>;

template <int NV>
using chain_t = container::chain<parameter::empty, 
                                 wrap::fix<1, filters::linkwitzriley<NV>>, 
                                 filters::linkwitzriley<NV>, 
                                 comp_t<NV>, 
                                 core::gain<NV>>;

template <int NV>
using split1_t = container::split<parameter::empty, 
                                  wrap::fix<1, core::gain<NV>>, 
                                  chain_t<NV>>;

template <int NV>
using multi1_t = container::multi<parameter::empty, 
                                  wrap::fix<1, svf_eq_t<NV>>, 
                                  wrap::fix<1, split1_t<NV>>>;

namespace DynamicEQ_t_parameters
{
// Parameter list for DynamicEQ_impl::DynamicEQ_t --------------------------------------------------

template <int NV>
using Frequency = parameter::chain<ranges::Identity, 
                                   parameter::plain<filters::linkwitzriley<NV>, 0>, 
                                   parameter::plain<DynamicEQ_impl::svf_eq_t<NV>, 0>, 
                                   parameter::plain<filters::linkwitzriley<NV>, 0>>;

template <int NV>
using Threshold = parameter::plain<DynamicEQ_impl::comp_t<NV>, 
                                   0>;
template <int NV>
using Ratio = parameter::plain<DynamicEQ_impl::comp_t<NV>, 
                               3>;
template <int NV>
using Attack = parameter::plain<DynamicEQ_impl::comp_t<NV>, 
                                1>;
template <int NV>
using Release = parameter::plain<DynamicEQ_impl::comp_t<NV>, 
                                 2>;
template <int NV>
using Smoothing = parameter::plain<DynamicEQ_impl::svf_eq_t<NV>, 
                                   3>;
template <int NV>
using DynamicEQ_t_plist = parameter::list<Threshold<NV>, 
                                          Ratio<NV>, 
                                          Attack<NV>, 
                                          Release<NV>, 
                                          Smoothing<NV>, 
                                          Frequency<NV>>;
}

template <int NV>
using DynamicEQ_t_ = container::chain<DynamicEQ_t_parameters::DynamicEQ_t_plist<NV>, 
                                      wrap::fix<2, multi1_t<NV>>>;

// =================================| Root node initialiser class |=================================

template <int NV> struct instance: public DynamicEQ_impl::DynamicEQ_t_<NV>
{
	
	struct metadata
	{
		static const int NumTables = 0;
		static const int NumSliderPacks = 0;
		static const int NumAudioFiles = 0;
		static const int NumFilters = 1;
		static const int NumDisplayBuffers = 0;
		
		SNEX_METADATA_ID(DynamicEQ);
		SNEX_METADATA_NUM_CHANNELS(2);
		SNEX_METADATA_ENCODED_PARAMETERS(102)
		{
			0x005B, 0x0000, 0x5400, 0x7268, 0x7365, 0x6F68, 0x646C, 0x0000, 
            0xC800, 0x00C2, 0x0000, 0x0000, 0xC800, 0x3EC2, 0xAD83, 0xCD40, 
            0xCCCC, 0x5B3D, 0x0001, 0x0000, 0x6152, 0x6974, 0x006F, 0x0000, 
            0x3F80, 0x0000, 0x4200, 0x0000, 0x3F80, 0x0000, 0x3F80, 0xD70A, 
            0x3C23, 0x025B, 0x0000, 0x4100, 0x7474, 0x6361, 0x006B, 0x0000, 
            0x0000, 0x0000, 0x437A, 0x0000, 0x4120, 0x81A3, 0x3EDC, 0xCCCD, 
            0x3DCC, 0x035B, 0x0000, 0x5200, 0x6C65, 0x6165, 0x6573, 0x0000, 
            0x0000, 0x0000, 0x7A00, 0x0043, 0x4800, 0xA342, 0xDC81, 0xCD3E, 
            0xCCCC, 0x5B3D, 0x0004, 0x0000, 0x6D53, 0x6F6F, 0x6874, 0x6E69, 
            0x0067, 0x0000, 0x0000, 0x0000, 0x3F80, 0x0000, 0x0000, 0x209B, 
            0x3E9A, 0x0000, 0x0000, 0x055B, 0x0000, 0x4600, 0x6572, 0x7571, 
            0x6E65, 0x7963, 0x0000, 0xA000, 0x0041, 0x9C40, 0x0046, 0xA000, 
            0x1A41, 0x6B6C, 0x003E, 0x0000, 0x0000, 0x0000
		};
	};
	
	instance()
	{
		// Node References -------------------------------------------------------------------------
		
		auto& multi1 = this->getT(0);                                 // DynamicEQ_impl::multi1_t<NV>
		auto& svf_eq = this->getT(0).getT(0);                         // DynamicEQ_impl::svf_eq_t<NV>
		auto& split1 = this->getT(0).getT(1);                         // DynamicEQ_impl::split1_t<NV>
		auto& gain = this->getT(0).getT(1).getT(0);                   // core::gain<NV>
		auto& chain = this->getT(0).getT(1).getT(1);                  // DynamicEQ_impl::chain_t<NV>
		auto& linkwitzriley = this->getT(0).getT(1).getT(1).getT(0);  // filters::linkwitzriley<NV>
		auto& linkwitzriley1 = this->getT(0).getT(1).getT(1).getT(1); // filters::linkwitzriley<NV>
		auto& comp = this->getT(0).getT(1).getT(1).getT(2);           // DynamicEQ_impl::comp_t<NV>
		auto& gain1 = this->getT(0).getT(1).getT(1).getT(3);          // core::gain<NV>
		
		// Parameter Connections -------------------------------------------------------------------
		
		this->getParameterT(0).connectT(0, comp); // Threshold -> comp::Threshhold
		
		this->getParameterT(1).connectT(0, comp); // Ratio -> comp::Ratio
		
		this->getParameterT(2).connectT(0, comp); // Attack -> comp::Attack
		
		this->getParameterT(3).connectT(0, comp); // Release -> comp::Release
		
		this->getParameterT(4).connectT(0, svf_eq); // Smoothing -> svf_eq::Smoothing
		
		auto& Frequency_p = this->getParameterT(5);
		Frequency_p.connectT(0, linkwitzriley);  // Frequency -> linkwitzriley::Frequency
		Frequency_p.connectT(1, svf_eq);         // Frequency -> svf_eq::Frequency
		Frequency_p.connectT(2, linkwitzriley1); // Frequency -> linkwitzriley1::Frequency
		
		// Modulation Connections ------------------------------------------------------------------
		
		comp.getParameter().connectT(0, svf_eq); // comp -> svf_eq::Gain
		
		// Default Values --------------------------------------------------------------------------
		
		;                                  // svf_eq::Frequency is automated
		svf_eq.setParameterT(1, 0.825299); // filters::svf_eq::Q
		;                                  // svf_eq::Gain is automated
		;                                  // svf_eq::Smoothing is automated
		svf_eq.setParameterT(4, 4.);       // filters::svf_eq::Mode
		svf_eq.setParameterT(5, 1.);       // filters::svf_eq::Enabled
		
		gain.setParameterT(0, 0.);  // core::gain::Gain
		gain.setParameterT(1, 20.); // core::gain::Smoothing
		gain.setParameterT(2, 0.);  // core::gain::ResetValue
		
		;                                     // linkwitzriley::Frequency is automated
		linkwitzriley.setParameterT(1, 1.);   // filters::linkwitzriley::Q
		linkwitzriley.setParameterT(2, 0.);   // filters::linkwitzriley::Gain
		linkwitzriley.setParameterT(3, 0.01); // filters::linkwitzriley::Smoothing
		linkwitzriley.setParameterT(4, 0.);   // filters::linkwitzriley::Mode
		linkwitzriley.setParameterT(5, 1.);   // filters::linkwitzriley::Enabled
		
		;                                      // linkwitzriley1::Frequency is automated
		linkwitzriley1.setParameterT(1, 1.);   // filters::linkwitzriley::Q
		linkwitzriley1.setParameterT(2, 0.);   // filters::linkwitzriley::Gain
		linkwitzriley1.setParameterT(3, 0.01); // filters::linkwitzriley::Smoothing
		linkwitzriley1.setParameterT(4, 1.);   // filters::linkwitzriley::Mode
		linkwitzriley1.setParameterT(5, 1.);   // filters::linkwitzriley::Enabled
		
		;                          // comp::Threshhold is automated
		;                          // comp::Attack is automated
		;                          // comp::Release is automated
		;                          // comp::Ratio is automated
		comp.setParameterT(4, 0.); // dynamics::comp::Sidechain
		
		gain1.setParameterT(0, -100.); // core::gain::Gain
		gain1.setParameterT(1, 20.);   // core::gain::Smoothing
		gain1.setParameterT(2, 0.);    // core::gain::ResetValue
		
		this->setParameterT(0, -100.);
		this->setParameterT(1, 1.);
		this->setParameterT(2, 10.);
		this->setParameterT(3, 50.);
		this->setParameterT(4, 0.);
		this->setParameterT(5, 20.);
		this->setExternalData({}, -1);
	}
	~instance() override
	{
		// Cleanup external data references --------------------------------------------------------
		
		this->setExternalData({}, -1);
	}
	
	static constexpr bool isPolyphonic() { return NV > 1; };
	
	static constexpr bool hasTail() { return true; };
	
	static constexpr bool isSuspendedOnSilence() { return false; };
	
	void setExternalData(const ExternalData& b, int index)
	{
		// External Data Connections ---------------------------------------------------------------
		
		this->getT(0).getT(0).setExternalData(b, index);                 // DynamicEQ_impl::svf_eq_t<NV>
		this->getT(0).getT(1).getT(1).getT(2).setExternalData(b, index); // DynamicEQ_impl::comp_t<NV>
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
using DynamicEQ = wrap::node<DynamicEQ_impl::instance<NV>>;
}


