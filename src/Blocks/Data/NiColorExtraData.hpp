#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiExtraData.hpp"
#include "Types/Color4.hpp"

// Extra data in the form of NiColorA (red, green, blue, alpha).
struct NIFORGE_API NiColorExtraData : NiExtraData
{
	Color4 data;

	NiColorExtraData(Reader& reader, const NiHeader& header) : NiExtraData(reader, header) {
		data = reader.read<Color4>();
	}
};
