#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiMeshModifier.hpp"

struct NIFORGE_API NiPSFacingQuadGenerator : NiMeshModifier
{
	NiPSFacingQuadGenerator(Reader& reader, const NiHeader& /*header*/)
		: NiMeshModifier(reader) {
	}
};
