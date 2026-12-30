#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/Animation/NiSingleInterpController.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiPSysEmitterCtlr : NiSingleInterpController
{
	std::string modifierName;
	int32_t visibilityInterpolator = -1;

	NiPSysEmitterCtlr(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader)
		, modifierName(header.getIndexString(reader))
		, visibilityInterpolator(reader.read<int32_t>()) {}
};
