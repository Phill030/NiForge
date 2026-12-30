#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include <cstdint>

struct NIFORGE_API NiPSSpawner : NiObject
{
	int32_t masterParticleSystem = -1;
	float percentageSpawned = 0.0f;
	uint32_t spawnSpeedFactor = 0;
	uint16_t minNumToSpawn = 0;
	uint16_t maxNumToSpawn = 0;
	float spawnSpeedChaos = 0.0f;
	float spawnDirChaos = 0.0f;
	float lifeSpan = 0.0f;
	float lifeSpanVar = 0.0f;
	uint8_t numGenerations = 0;
	uint8_t useTargetScale = 0;
	uint8_t useTargetRotation = 0;
	uint8_t useSourceVelocity = 0;

	NiPSSpawner(Reader& reader, const NiHeader& /*header*/) {
		masterParticleSystem = reader.read<int32_t>();
		percentageSpawned = reader.read<float>();
		spawnSpeedFactor = reader.read<uint32_t>();
		minNumToSpawn = reader.read<uint16_t>();
		maxNumToSpawn = reader.read<uint16_t>();
		spawnSpeedChaos = reader.read<float>();
		spawnDirChaos = reader.read<float>();
		lifeSpan = reader.read<float>();
		lifeSpanVar = reader.read<float>();
		numGenerations = reader.read<uint8_t>();
		useTargetScale = reader.read<uint8_t>();
		useTargetRotation = reader.read<uint8_t>();
		useSourceVelocity = reader.read<uint8_t>();
	}
};
