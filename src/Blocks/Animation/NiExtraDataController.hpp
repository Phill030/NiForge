#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiSingleInterpController.hpp"
#include <string>

// Abstract base class for controllers that animate NiExtraData objects.
struct NIFORGE_API NiExtraDataController : NiSingleInterpController
{
	std::string extraDataName;

	NiExtraDataController(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader) {
		extraDataName = header.getIndexString(reader);
	}
};
