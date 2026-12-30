#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSysMeshUpdateModifier : NiPSysModifier
{
	uint32_t numMeshes = 0;
	std::vector<int32_t> meshes;

	NiPSysMeshUpdateModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		numMeshes = reader.read<uint32_t>();
		meshes.reserve(numMeshes);
		for (uint32_t i = 0; i < numMeshes; ++i) {
			meshes.push_back(reader.read<int32_t>());
		}
	}
};
