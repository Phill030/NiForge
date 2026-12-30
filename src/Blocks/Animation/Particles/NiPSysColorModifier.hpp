#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysColorModifier : NiPSysModifier
{
	int32_t data = -1;

	NiPSysColorModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, data(reader.read<int32_t>()) {}
};
