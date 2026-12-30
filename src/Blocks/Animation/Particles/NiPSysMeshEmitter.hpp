#pragma once
#include "NiPSysEmitter.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSysMeshEmitter : NiPSysEmitter
{
	uint32_t numEmitterMeshes = 0;
	std::vector<int32_t> emitterMeshes;
	uint32_t initialVelocityType = 0;
	uint32_t emissionType = 0;
	Vector3 emissionAxis{ 1.0f, 0.0f, 0.0f };

	NiPSysMeshEmitter(Reader& reader, const NiHeader& header)
		: NiPSysEmitter(reader, header) {
		numEmitterMeshes = reader.read<uint32_t>();
		emitterMeshes.reserve(numEmitterMeshes);
		for (uint32_t i = 0; i < numEmitterMeshes; ++i) {
			emitterMeshes.push_back(reader.read<int32_t>());
		}
		initialVelocityType = reader.read<uint32_t>();
		emissionType = reader.read<uint32_t>();
		emissionAxis.x = reader.read<float>();
		emissionAxis.y = reader.read<float>();
		emissionAxis.z = reader.read<float>();
	}
};
