#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiSingleInterpController.hpp"

struct NIFORGE_API NiBoolInterpController : NiSingleInterpController
{
	NiBoolInterpController(Reader& reader) : NiSingleInterpController(reader) {}
};

struct NIFORGE_API NiVisController : NiBoolInterpController
{
	NiVisController(Reader& reader, const NiHeader& header)
		: NiBoolInterpController(reader) {
		(void)header;
	}
};
