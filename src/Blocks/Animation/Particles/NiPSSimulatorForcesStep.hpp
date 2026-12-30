#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSSimulator.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSSimulatorForcesStep : NiPSSimulatorStep
{
	uint32_t numForces = 0;
	std::vector<int32_t> forces;

	NiPSSimulatorForcesStep(Reader& reader, const NiHeader& /*header*/) {
		numForces = reader.read<uint32_t>();
		forces.reserve(numForces);
		for (uint32_t i = 0; i < numForces; ++i) {
			forces.push_back(reader.read<int32_t>());
		}
	}
};
