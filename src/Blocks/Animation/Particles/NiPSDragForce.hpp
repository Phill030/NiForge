#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSGravityForce.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>

struct NIFORGE_API NiPSDragForce : NiPSForce
{
	Vector3 dragAxis;
	float percentage = 0.0f;
	float range = 0.0f;
	float rangeFalloff = 0.0f;
	int32_t dragObject = -1;

	NiPSDragForce(Reader& reader, const NiHeader& header)
		: NiPSForce(reader, header) {
		dragAxis = reader.read<Vector3>();
		percentage = reader.read<float>();
		range = reader.read<float>();
		rangeFalloff = reader.read<float>();
		dragObject = reader.read<int32_t>();
	}
};
