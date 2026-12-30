#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPointLight.hpp"

// Spot light source extending NiPointLight with cone angles and falloff exponent.
struct NIFORGE_API NiSpotLight : NiPointLight
{
	float outerSpotAngle = 0.0f;
	float innerSpotAngle = 0.0f;
	float exponent = 1.0f;

	NiSpotLight(Reader& reader, const NiHeader& header) : NiPointLight(reader, header) {
		outerSpotAngle = reader.read<float>();
		if (header.version >= 0x14020005u) { // >= 20.2.0.5
			innerSpotAngle = reader.read<float>();
		}
		exponent = reader.read<float>();
	}
};
