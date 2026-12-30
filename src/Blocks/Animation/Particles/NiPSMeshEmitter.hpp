#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSBoxEmitter.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSMeshEmitter : NiPSEmitter
{
	uint32_t numEmitterMeshes = 0;
	std::vector<int32_t> emitterMeshes;
	Vector3 emitAxis;
	uint32_t initialVelocityType = 0;
	uint32_t emissionType = 0;

	NiPSMeshEmitter(Reader& reader, const NiHeader& header)
		: NiPSEmitter(reader, header) {
		numEmitterMeshes = reader.read<uint32_t>();
		emitterMeshes.reserve(numEmitterMeshes);
		for (uint32_t i = 0; i < numEmitterMeshes; ++i) {
			emitterMeshes.push_back(reader.read<int32_t>());
		}
		emitAxis = reader.read<Vector3>();
		initialVelocityType = reader.read<uint32_t>();
		emissionType = reader.read<uint32_t>();
	}
};
