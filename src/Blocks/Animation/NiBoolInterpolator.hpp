#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiKeyBasedInterpolator.hpp"
#include "Blocks/Data/NiBoolData.hpp"
#include "Types/Ref.hpp"
#include <cstdint>

struct NIFORGE_API NiBoolInterpolator : NiKeyBasedInterpolator
{
	uint8_t value = 0;
	Ref<NiBoolData> data;

	NiBoolInterpolator(Reader& reader, const NiHeader& /*header*/)
		: value(reader.read<uint8_t>()), data(reader) {
	}
};
