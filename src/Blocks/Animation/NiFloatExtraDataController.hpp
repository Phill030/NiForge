#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiExtraDataController.hpp"

// Animates an NiFloatExtraData object attached to an NiAVObject.
struct NIFORGE_API NiFloatExtraDataController : NiExtraDataController
{
	NiFloatExtraDataController(Reader& reader, const NiHeader& header)
		: NiExtraDataController(reader, header) {
	}
};
