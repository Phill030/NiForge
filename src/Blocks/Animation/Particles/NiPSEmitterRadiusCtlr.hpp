#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "../NiSingleInterpController.hpp"
#include <string>

struct NIFORGE_API NiPSEmitterCtlr : NiSingleInterpController
{
	std::string emitterName;

	NiPSEmitterCtlr(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader)
		, emitterName(header.getIndexString(reader)) {
	}
};

struct NIFORGE_API NiPSEmitterRadiusCtlr : NiPSEmitterCtlr
{
	NiPSEmitterRadiusCtlr(Reader& reader, const NiHeader& header)
		: NiPSEmitterCtlr(reader, header) {
	}
};
