#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSEmitterRadiusCtlr.hpp"

struct NIFORGE_API NiPSEmitterSpeedCtlr : NiPSEmitterCtlr
{
	NiPSEmitterSpeedCtlr(Reader& reader, const NiHeader& header)
		: NiPSEmitterCtlr(reader, header) {
	}
};
