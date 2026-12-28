#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiFloatInterpController.hpp"

struct NIFORGE_API NiLightDimmerController : NiFloatInterpController
{
	NiLightDimmerController(Reader& reader, const NiHeader& header)
		: NiFloatInterpController(reader) {
		(void)header;
	}
};
