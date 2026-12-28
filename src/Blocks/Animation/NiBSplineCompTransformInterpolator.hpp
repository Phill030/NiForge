#pragma once
#include "NiInterpolator.hpp"
#include "NiTransformInterpolator.hpp"
#include "NiBSplineData.hpp"
#include "NiBSplineBasisData.hpp"
#include "Types/Ref.hpp"
#include <cstdint>

struct NIFORGE_API NiBSplineCompTransformInterpolator : NiInterpolator
{
	static constexpr uint32_t INVALID_HANDLE = 0xFFFFu;

	float startTime = 0.0f;
	float stopTime = 0.0f;
	Ref<NiBSplineData> splineData;
	Ref<NiBSplineBasisData> basisData;
	NiQuatTransform transform;

	uint32_t translationHandle = INVALID_HANDLE;
	uint32_t rotationHandle = INVALID_HANDLE;
	uint32_t scaleHandle = INVALID_HANDLE;

	float translationOffset = 0.0f;
	float translationHalfRange = 0.0f;
	float rotationOffset = 0.0f;
	float rotationHalfRange = 0.0f;
	float scaleOffset = 0.0f;
	float scaleHalfRange = 0.0f;

	NiBSplineCompTransformInterpolator(Reader& reader, const NiHeader& /*header*/) : NiInterpolator() {
		startTime = reader.read<float>();
		stopTime = reader.read<float>();
		splineData = Ref<NiBSplineData>(reader);
		basisData = Ref<NiBSplineBasisData>(reader);
		transform.translation = reader.read<Vector3>();
		transform.rotation = reader.read<Quaternion>();
		transform.scale = reader.read<float>();

		translationHandle = reader.read<uint32_t>();
		rotationHandle = reader.read<uint32_t>();
		scaleHandle = reader.read<uint32_t>();

		translationOffset = reader.read<float>();
		translationHalfRange = reader.read<float>();
		rotationOffset = reader.read<float>();
		rotationHalfRange = reader.read<float>();
		scaleOffset = reader.read<float>();
		scaleHalfRange = reader.read<float>();
	}
};
