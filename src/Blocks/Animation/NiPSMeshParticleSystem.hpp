#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSParticleSystem.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSMeshParticleSystem : NiPSParticleSystem
{
	uint32_t numGenerations = 0;
	std::vector<int32_t> masterParticles;
	uint32_t poolSize = 0;
	uint8_t autoFillPools = 0;

	NiPSMeshParticleSystem(Reader& reader, const NiHeader& header)
		: NiPSParticleSystem(reader, header) {
		numGenerations = reader.read<uint32_t>();
		masterParticles.reserve(numGenerations);
		for (uint32_t i = 0; i < numGenerations; ++i) {
			masterParticles.push_back(reader.read<int32_t>());
		}
		poolSize = reader.read<uint32_t>();
		autoFillPools = reader.read<uint8_t>();
	}
};
