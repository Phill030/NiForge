#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiMeshModifier.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSSimulatorStep : NiObject
{
	virtual ~NiPSSimulatorStep() = default;
};

struct NIFORGE_API NiPSSimulator : NiMeshModifier
{
	uint32_t numSimulationSteps = 0;
	std::vector<Ref<NiPSSimulatorStep>> simulationSteps;

	NiPSSimulator(Reader& reader, const NiHeader& /*header*/)
		: NiMeshModifier(reader) {
		numSimulationSteps = reader.read<uint32_t>();
		simulationSteps.reserve(numSimulationSteps);
		for (uint32_t i = 0; i < numSimulationSteps; ++i) {
			simulationSteps.push_back(Ref<NiPSSimulatorStep>(reader));
		}
	}
};
