#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSEmitterRadiusCtlr.hpp"

struct NIFORGE_API NiPSEmitterLifeSpanCtlr : NiPSEmitterCtlr
{
	NiPSEmitterLifeSpanCtlr(Reader& reader, const NiHeader& header)
		: NiPSEmitterCtlr(reader, header) {
	}
};
