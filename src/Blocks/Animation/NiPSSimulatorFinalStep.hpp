#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSSimulator.hpp"

struct NIFORGE_API NiPSSimulatorFinalStep : NiPSSimulatorStep
{
	NiPSSimulatorFinalStep(Reader& /*reader*/, const NiHeader& /*header*/) {
	}
};
