#pragma once
#include "NiObject.hpp"
#include "Reader.hpp"
#include <cstdint>
#include <vector>

// Base class for mesh modifiers (NiSkinningMeshModifier, NiMorphMeshModifier, etc.).
struct NIFORGE_API NiMeshModifier : NiObject
{
	uint32_t numSubmitPoints = 0;
	std::vector<uint16_t> submitPoints;
	uint32_t numCompletePoints = 0;
	std::vector<uint16_t> completePoints;

	NiMeshModifier(Reader& reader) {
		numSubmitPoints = reader.read<uint32_t>();
		submitPoints.reserve(numSubmitPoints);
		for (uint32_t i = 0; i < numSubmitPoints; ++i) {
			submitPoints.push_back(reader.read<uint16_t>());
		}

		numCompletePoints = reader.read<uint32_t>();
		completePoints.reserve(numCompletePoints);
		for (uint32_t i = 0; i < numCompletePoints; ++i) {
			completePoints.push_back(reader.read<uint16_t>());
		}
	}
};
