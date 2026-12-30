#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysGrowFadeModifier : NiPSysModifier
{
	float growTime = 0.0f;
	uint16_t growGeneration = 0;
	float fadeTime = 0.0f;
	uint16_t fadeGeneration = 0;

	NiPSysGrowFadeModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		growTime = reader.read<float>();
		growGeneration = reader.read<uint16_t>();
		fadeTime = reader.read<float>();
		fadeGeneration = reader.read<uint16_t>();
	}
};
