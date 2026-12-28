#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiSingleInterpController.hpp"
#include <cstdint>

struct NIFORGE_API NiMaterialColorController : NiSingleInterpController
{
	// 0 = AMBIENT, 1 = DIFFUSE, 2 = SPECULAR, 3 = SELF_ILLUM
	uint16_t targetColor = 0;

	NiMaterialColorController(Reader& reader, const NiHeader& /*header*/)
		: NiSingleInterpController(reader) {
		targetColor = reader.read<uint16_t>();
	}
};
