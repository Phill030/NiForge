#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiLight.hpp"

// Directional light source shining along its local +X axis.
struct NIFORGE_API NiDirectionalLight : NiLight
{
	NiDirectionalLight(Reader& reader, const NiHeader& header) : NiLight(reader, header) {
	}
};
