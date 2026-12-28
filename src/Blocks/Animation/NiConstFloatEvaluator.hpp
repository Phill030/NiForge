#pragma once
#include "NiEvaluator.hpp"

struct NIFORGE_API NiConstFloatEvaluator : NiEvaluator
{
	float value = 0.0f;

	NiConstFloatEvaluator(Reader& reader, const NiHeader& header)
		: NiEvaluator(reader, header) {
		value = reader.read<float>();
	}
};
