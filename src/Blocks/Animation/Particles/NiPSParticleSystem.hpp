#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiMesh.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSParticleSystem : NiMesh
{
	int32_t simulator = -1;
	int32_t generator = -1;
	uint32_t numEmitters = 0;
	std::vector<int32_t> emitters;
	uint32_t numSpawners = 0;
	std::vector<int32_t> spawners;
	int32_t deathSpawner = -1;
	uint32_t maxNumParticles = 0;
	uint8_t hasColors = 0;
	uint8_t hasRotations = 0;
	uint8_t hasRotationAxes = 0;
	uint8_t worldSpace = 1;

	NiPSParticleSystem(Reader& reader, const NiHeader& header)
		: NiMesh(reader, header) {
		simulator = reader.read<int32_t>();
		generator = reader.read<int32_t>();
		numEmitters = reader.read<uint32_t>();
		emitters.reserve(numEmitters);
		for (uint32_t i = 0; i < numEmitters; ++i) {
			emitters.push_back(reader.read<int32_t>());
		}
		numSpawners = reader.read<uint32_t>();
		spawners.reserve(numSpawners);
		for (uint32_t i = 0; i < numSpawners; ++i) {
			spawners.push_back(reader.read<int32_t>());
		}
		deathSpawner = reader.read<int32_t>();
		maxNumParticles = reader.read<uint32_t>();
		hasColors = reader.read<uint8_t>();
		hasRotations = reader.read<uint8_t>();
		hasRotationAxes = reader.read<uint8_t>();
		worldSpace = reader.read<uint8_t>();
	}
};
