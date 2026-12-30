#pragma once
#include "NiPSysModifier.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysAgeDeathModifier : NiPSysModifier
{
	bool spawnOnDeath = false;
	int32_t spawnModifier = -1;

	NiPSysAgeDeathModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, spawnOnDeath(reader.read<uint8_t>() != 0)
		, spawnModifier(reader.read<int32_t>()) {}
};
