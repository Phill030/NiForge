#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiDynamicEffect.hpp"
#include "Types/Color3.hpp"

// Abstract base class for lights (NiDirectionalLight, NiPointLight, NiSpotLight, NiAmbientLight).
struct NIFORGE_API NiLight : NiDynamicEffect
{
	float dimmer;
	Color3 ambientColor;
	Color3 diffuseColor;
	Color3 specularColor;

	NiLight(Reader& reader, const NiHeader& header) : NiDynamicEffect(reader, header) {
		dimmer = reader.read<float>();
		ambientColor = reader.read<Color3>();
		diffuseColor = reader.read<Color3>();
		specularColor = reader.read<Color3>();
	}
};
