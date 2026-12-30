#pragma once
#include "NiPSysModifier.hpp"
#include "Types/Vector3.hpp"

struct NIFORGE_API NiPSysRotationModifier : NiPSysModifier
{
	float initialRotationSpeed = 0.0f;
	float initialRotationSpeedVariation = 0.0f;
	float initialRotationAngle = 0.0f;
	float initialRotationAngleVariation = 0.0f;
	bool randomRotSpeedSign = false;
	bool randomInitialAxis = false;
	Vector3 initialAxis{ 1.0f, 0.0f, 0.0f };

	NiPSysRotationModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		initialRotationSpeed = reader.read<float>();
		initialRotationSpeedVariation = reader.read<float>();
		initialRotationAngle = reader.read<float>();
		initialRotationAngleVariation = reader.read<float>();
		randomRotSpeedSign = reader.read<uint8_t>() != 0;
		randomInitialAxis = reader.read<uint8_t>() != 0;
		initialAxis.x = reader.read<float>();
		initialAxis.y = reader.read<float>();
		initialAxis.z = reader.read<float>();
	}
};
