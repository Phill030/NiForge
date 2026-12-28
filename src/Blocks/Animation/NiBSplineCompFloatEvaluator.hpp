#pragma once
#include "NiEvaluator.hpp"
#include "NiBSplineData.hpp"
#include "NiBSplineBasisData.hpp"
#include "Types/Ref.hpp"
#include <cstdint>

struct NIFORGE_API NiBSplineCompFloatEvaluator : NiEvaluator
{
	float startTime = 0.0f;
	float stopTime = 0.0f;
	Ref<NiBSplineData> splineData;
	Ref<NiBSplineBasisData> basisData;
	uint32_t scalarHandle = 0xFFFFFFFFu;
	float scalarOffset = 0.0f;
	float scalarHalfRange = 0.0f;

	NiBSplineCompFloatEvaluator(Reader& reader, const NiHeader& header)
		: NiEvaluator(reader, header) {
		startTime = reader.read<float>();
		stopTime = reader.read<float>();
		splineData = Ref<NiBSplineData>(reader);
		basisData = Ref<NiBSplineBasisData>(reader);
		scalarHandle = reader.read<uint32_t>();
		scalarOffset = reader.read<float>();
		scalarHalfRange = reader.read<float>();
	}
};
