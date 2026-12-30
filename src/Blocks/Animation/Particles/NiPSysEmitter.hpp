#pragma once
#include "NiPSysModifier.hpp"
#include "Types/Color4.hpp"

struct NIFORGE_API NiPSysEmitter : NiPSysModifier
{
	float speed = 0.0f;
	float speedVariation = 0.0f;
	float declination = 0.0f;
	float declinationVariation = 0.0f;
	float planarAngle = 0.0f;
	float planarAngleVariation = 0.0f;
	Color4 initialColor{ 1.0f, 1.0f, 1.0f, 1.0f };
	float initialRadius = 1.0f;
	float radiusVariation = 0.0f;
	float lifeSpan = 1.0f;
	float lifeSpanVariation = 0.0f;

	NiPSysEmitter(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		speed = reader.read<float>();
		speedVariation = reader.read<float>();
		declination = reader.read<float>();
		declinationVariation = reader.read<float>();
		planarAngle = reader.read<float>();
		planarAngleVariation = reader.read<float>();
		initialColor.r = reader.read<float>();
		initialColor.g = reader.read<float>();
		initialColor.b = reader.read<float>();
		initialColor.a = reader.read<float>();
		initialRadius = reader.read<float>();
		radiusVariation = reader.read<float>();
		lifeSpan = reader.read<float>();
		lifeSpanVariation = reader.read<float>();
	}
};
