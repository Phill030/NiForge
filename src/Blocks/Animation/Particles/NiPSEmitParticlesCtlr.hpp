#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "../NiSingleInterpController.hpp"
#include "../NiInterpolator.hpp"
#include "Types/Ref.hpp"
#include <string>

struct NIFORGE_API NiPSEmitParticlesCtlr : NiSingleInterpController
{
	std::string emitterName;
	Ref<NiInterpolator> emitterActiveInterpolator;

	NiPSEmitParticlesCtlr(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader)
		, emitterName(header.getIndexString(reader))
		, emitterActiveInterpolator(reader) {
	}
};
