#pragma once
#include "NiPSysData.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiMeshPSysData : NiPSysData
{
	uint32_t defaultPoolSize = 0;
	bool fillPoolsOnLoad = false;
	uint32_t numGenerations = 0;
	std::vector<uint32_t> generationPoolSize;
	int32_t particleMeshes = -1;

	NiMeshPSysData(Reader& reader, const NiHeader& header)
		: NiPSysData(reader, header) {
		defaultPoolSize = reader.read<uint32_t>();
		fillPoolsOnLoad = reader.read<uint8_t>() != 0;
		numGenerations = reader.read<uint32_t>();
		generationPoolSize.reserve(numGenerations);
		for (uint32_t i = 0; i < numGenerations; ++i) {
			generationPoolSize.push_back(reader.read<uint32_t>());
		}
		particleMeshes = reader.read<int32_t>();
	}
};
