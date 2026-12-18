#pragma once
#include "Reader.hpp"
#include "Core/NiHeader.hpp"
#include "NiSourceTexture.hpp"

// Represents cube maps created from six image files, six pixel data blocks, or a single pixel data block with six faces.
struct NIFORGE_API NiSourceCubeMap : NiSourceTexture
{
	NiSourceCubeMap(Reader& reader, const NiHeader& header)
		: NiSourceTexture(reader, header) {
	}
};
