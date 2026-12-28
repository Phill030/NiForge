#pragma once
#include "NiEvaluator.hpp"
#include "NiTransformInterpolator.hpp"
#include "Blocks/Data/NiTransformData.hpp"
#include "Types/Ref.hpp"

struct NIFORGE_API NiTransformEvaluator : NiEvaluator
{
	NiQuatTransform transform;
	Ref<NiTransformData> data;

	NiTransformEvaluator(Reader& reader, const NiHeader& header)
		: NiEvaluator(reader, header) {
		transform.translation = reader.read<Vector3>();
		transform.rotation = reader.read<Quaternion>();
		transform.scale = reader.read<float>();
		data = Ref<NiTransformData>(reader);
	}
};
