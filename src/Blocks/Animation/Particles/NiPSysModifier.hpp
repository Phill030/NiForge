#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiPSysModifier : NiObject
{
	std::string name;
	uint32_t order = 0;
	int32_t target = -1;
	bool active = true;

	NiPSysModifier(Reader& reader, const NiHeader& header)
		: NiObject()
		, name(header.getIndexString(reader))
		, order(reader.read<uint32_t>())
		, target(reader.read<int32_t>())
		, active(reader.read<uint8_t>() != 0) {
	}
};
