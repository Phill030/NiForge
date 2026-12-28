#pragma once
#include "Blocks/NiObject.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include <cstdint>

struct NIFORGE_API NiBSplineBasisData : NiObject
{
	uint32_t numControlPoints = 0;

	NiBSplineBasisData(Reader& reader, const NiHeader& /*header*/) : NiObject() {
		numControlPoints = reader.read<uint32_t>();
	}
};
