#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "../NiSingleInterpController.hpp"
#include <string>

struct NIFORGE_API NiPSForceActiveCtlr : NiSingleInterpController
{
	std::string forceName;

	NiPSForceActiveCtlr(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader)
		, forceName(header.getIndexString(reader)) {
	}
};
