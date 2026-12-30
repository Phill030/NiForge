#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysSpawnModifier : NiPSysModifier
{
	uint16_t numSpawnGenerations = 0;
	float percentageSpawned = 1.0f;
	uint16_t minNumToSpawn = 1;
	uint16_t maxNumToSpawn = 1;
	float spawnSpeedChaos = 0.0f;
	float spawnDirChaos = 0.0f;
	float lifeSpan = 0.0f;
	float lifeSpanVariation = 0.0f;

	NiPSysSpawnModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		numSpawnGenerations = reader.read<uint16_t>();
		percentageSpawned = reader.read<float>();
		minNumToSpawn = reader.read<uint16_t>();
		maxNumToSpawn = reader.read<uint16_t>();
		spawnSpeedChaos = reader.read<float>();
		spawnDirChaos = reader.read<float>();
		lifeSpan = reader.read<float>();
		lifeSpanVariation = reader.read<float>();
	}
};
