#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSSimulator.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSSimulatorCollidersStep : NiPSSimulatorStep
{
	uint32_t numColliders = 0;
	std::vector<int32_t> colliders;

	NiPSSimulatorCollidersStep(Reader& reader, const NiHeader& /*header*/) {
		numColliders = reader.read<uint32_t>();
		colliders.reserve(numColliders);
		for (uint32_t i = 0; i < numColliders; ++i) {
			colliders.push_back(reader.read<int32_t>());
		}
	}
};
