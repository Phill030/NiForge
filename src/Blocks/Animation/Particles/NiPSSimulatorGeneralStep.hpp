#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSSimulator.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiPSColorKey
{
	float time = 0.0f;
	uint8_t r = 0, g = 0, b = 0, a = 255;
};

struct NIFORGE_API NiPSFloatKey
{
	float time = 0.0f;
	float value = 0.0f;
};

struct NIFORGE_API NiPSSimulatorGeneralStep : NiPSSimulatorStep
{
	uint8_t numColorKeys = 0;
	std::vector<NiPSColorKey> colorKeys;
	uint8_t colorLoopBehavior = 0;

	uint8_t numRotationKeys = 0;
	std::vector<NiPSFloatKey> rotationKeys;
	uint8_t rotationLoopBehavior = 0;

	float growTime = 0.0f;
	float shrinkTime = 0.0f;
	uint16_t growGeneration = 0;
	uint16_t shrinkGeneration = 0;

	uint8_t numSizeKeys = 0;
	std::vector<NiPSFloatKey> sizeKeys;
	uint8_t sizeLoopBehavior = 0;

	NiPSSimulatorGeneralStep(Reader& reader, const NiHeader& header) {
		numColorKeys = reader.read<uint8_t>();
		colorKeys.reserve(numColorKeys);
		for (uint8_t i = 0; i < numColorKeys; ++i) {
			NiPSColorKey k;
			k.time = reader.read<float>();
			k.r = reader.read<uint8_t>();
			k.g = reader.read<uint8_t>();
			k.b = reader.read<uint8_t>();
			k.a = reader.read<uint8_t>();
			colorKeys.push_back(k);
		}

		// In Gamebryo 20.6.0.0 (Wizard101), there are no color/rotation/size loop/key
		// arrays here — only grow/shrink time and generation immediately after color keys.
		if (header.version <= NiVersion(20, 6, 0, 0)) {
			growTime = reader.read<float>();
			shrinkTime = reader.read<float>();
			growGeneration = reader.read<uint16_t>();
			shrinkGeneration = reader.read<uint16_t>();
			return;
		}

		colorLoopBehavior = reader.read<uint8_t>();

		numRotationKeys = reader.read<uint8_t>();
		rotationKeys.reserve(numRotationKeys);
		for (uint8_t i = 0; i < numRotationKeys; ++i) {
			NiPSFloatKey k;
			k.time = reader.read<float>();
			k.value = reader.read<float>();
			rotationKeys.push_back(k);
		}
		rotationLoopBehavior = reader.read<uint8_t>();

		growTime = reader.read<float>();
		shrinkTime = reader.read<float>();

		numSizeKeys = reader.read<uint8_t>();
		sizeKeys.reserve(numSizeKeys);
		for (uint8_t i = 0; i < numSizeKeys; ++i) {
			NiPSFloatKey k;
			k.time = reader.read<float>();
			k.value = reader.read<float>();
			sizeKeys.push_back(k);
		}
		if (numSizeKeys > 0) {
			sizeLoopBehavior = reader.read<uint8_t>();
		}
	}
};
