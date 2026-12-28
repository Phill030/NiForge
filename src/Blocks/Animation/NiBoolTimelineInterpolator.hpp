#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiBoolInterpolator.hpp"

struct NIFORGE_API NiBoolTimelineInterpolator : NiBoolInterpolator
{
	NiBoolTimelineInterpolator(Reader& reader, const NiHeader& header)
		: NiBoolInterpolator(reader, header) {
	}
};
