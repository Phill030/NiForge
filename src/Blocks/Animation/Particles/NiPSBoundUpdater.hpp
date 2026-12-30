#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include <cstdint>

struct NIFORGE_API NiPSBoundUpdater : NiObject
{
	uint16_t updateSkip = 0;

	NiPSBoundUpdater(Reader& reader, const NiHeader& /*header*/)
		: updateSkip(reader.read<uint16_t>()) {
	}
};
