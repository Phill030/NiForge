#pragma once
#include "NiPSysModifier.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>

struct NIFORGE_API NiPSysGravityModifier : NiPSysModifier
{
	int32_t gravityObject = -1;
	Vector3 gravityAxis{ 0.0f, 0.0f, 1.0f };
	float decay = 0.0f;
	float strength = 0.0f;
	uint32_t forceType = 0;
	float turbulence = 0.0f;
	float turbulenceScale = 1.0f;

	NiPSysGravityModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		gravityObject = reader.read<int32_t>();
		gravityAxis.x = reader.read<float>();
		gravityAxis.y = reader.read<float>();
		gravityAxis.z = reader.read<float>();
		decay = reader.read<float>();
		strength = reader.read<float>();
		forceType = reader.read<uint32_t>();
		turbulence = reader.read<float>();
		turbulenceScale = reader.read<float>();
	}
};
