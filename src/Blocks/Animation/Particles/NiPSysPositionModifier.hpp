#pragma once
#include "NiPSysModifier.hpp"

struct NIFORGE_API NiPSysPositionModifier : NiPSysModifier
{
	NiPSysPositionModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {}
};
