#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiFloatInterpController.hpp"

struct NIFORGE_API NiAlphaController : NiFloatInterpController
{
	NiAlphaController(Reader& reader, const NiHeader& header)
		: NiFloatInterpController(reader) {
		(void)header;
	}
};
