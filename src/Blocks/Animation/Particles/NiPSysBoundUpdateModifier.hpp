#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysBoundUpdateModifier : NiPSysModifier
{
	uint16_t updateSkip = 0;

	NiPSysBoundUpdateModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, updateSkip(reader.read<uint16_t>()) {}
};
