#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiLight.hpp"

// Ambient light source.
struct NIFORGE_API NiAmbientLight : NiLight
{
	NiAmbientLight(Reader& reader, const NiHeader& header) : NiLight(reader, header) {
	}
};
