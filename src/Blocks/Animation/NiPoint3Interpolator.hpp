#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiKeyBasedInterpolator.hpp"
#include "Blocks/Data/NiPosData.hpp"
#include "Types/Vector3.hpp"
#include "Types/Ref.hpp"

struct NIFORGE_API NiPoint3Interpolator : NiKeyBasedInterpolator
{
	Vector3 value;
	Ref<NiPosData> data;

	NiPoint3Interpolator(Reader& reader, const NiHeader& /*header*/)
		: value(reader.read<Vector3>()), data(reader) {
	}
};
