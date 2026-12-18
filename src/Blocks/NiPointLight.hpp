#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiLight.hpp"

// Point light source with constant, linear, and quadratic attenuation.
struct NIFORGE_API NiPointLight : NiLight
{
	float constantAttenuation;
	float linearAttenuation;
	float quadraticAttenuation;

	NiPointLight(Reader& reader, const NiHeader& header) : NiLight(reader, header) {
		constantAttenuation = reader.read<float>();
		linearAttenuation = reader.read<float>();
		quadraticAttenuation = reader.read<float>();
	}
};
