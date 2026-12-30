#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiPSForce : NiObject
{
	std::string name;
	uint32_t type = 0;
	uint8_t active = 1;

	NiPSForce(Reader& reader, const NiHeader& header) {
		name = header.getIndexString(reader);
		type = reader.read<uint32_t>();
		active = reader.read<uint8_t>();
	}
};

struct NIFORGE_API NiPSGravityForce : NiPSForce
{
	Vector3 gravityAxis;
	float decay = 0.0f;
	float strength = 0.0f;
	uint32_t forceType = 0;
	float turbulence = 0.0f;
	float turbulenceScale = 1.0f;
	int32_t gravityObject = -1;

	NiPSGravityForce(Reader& reader, const NiHeader& header)
		: NiPSForce(reader, header) {
		gravityAxis = reader.read<Vector3>();
		decay = reader.read<float>();
		strength = reader.read<float>();
		forceType = reader.read<uint32_t>();
		turbulence = reader.read<float>();
		turbulenceScale = reader.read<float>();
		gravityObject = reader.read<int32_t>();
	}
};
