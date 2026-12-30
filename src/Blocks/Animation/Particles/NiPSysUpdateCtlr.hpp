#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/Animation/NiTimeController.hpp"

struct NIFORGE_API NiPSysUpdateCtlr : NiTimeController
{
	NiPSysUpdateCtlr(Reader& reader, const NiHeader& /*header*/)
		: NiTimeController(reader) {}
};
