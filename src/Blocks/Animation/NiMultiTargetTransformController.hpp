#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/Animation/NiTimeController.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiMultiTargetTransformController : NiTimeController
{
	uint16_t numExtraTargets = 0;
	std::vector<int32_t> extraTargets;

	NiMultiTargetTransformController(Reader& reader, const NiHeader& /*header*/)
		: NiTimeController(reader) {
		numExtraTargets = reader.read<uint16_t>();
		extraTargets.reserve(numExtraTargets);
		for (uint16_t i = 0; i < numExtraTargets; ++i) {
			extraTargets.push_back(reader.read<int32_t>());
		}
	}
};
