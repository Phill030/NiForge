#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "../NiTimeController.hpp"

struct NIFORGE_API NiPSResetOnLoopCtlr : NiTimeController
{
	NiPSResetOnLoopCtlr(Reader& reader, const NiHeader& /*header*/)
		: NiTimeController(reader) {
	}
};
