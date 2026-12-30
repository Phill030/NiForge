#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiInterpolator.hpp"
#include "Types/Vector3.hpp"
#include "Types/Quaternion.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiLookAtInterpolator : NiInterpolator
{
	uint16_t flags = 0;
	int32_t lookAt = -1;
	std::string drivenName;
	Vector3 translation{ 0.0f, 0.0f, 0.0f };
	Quaternion rotation{ 1.0f, 0.0f, 0.0f, 0.0f };
	float scale = 1.0f;
	int32_t translateInterpolator = -1;
	int32_t rollInterpolator = -1;
	int32_t scaleInterpolator = -1;

	NiLookAtInterpolator(Reader& reader, const NiHeader& header) {
		flags = reader.read<uint16_t>();
		lookAt = reader.read<int32_t>();
		drivenName = header.getIndexString(reader);
		translation.x = reader.read<float>();
		translation.y = reader.read<float>();
		translation.z = reader.read<float>();
		rotation.w = reader.read<float>();
		rotation.x = reader.read<float>();
		rotation.y = reader.read<float>();
		rotation.z = reader.read<float>();
		scale = reader.read<float>();
		translateInterpolator = reader.read<int32_t>();
		rollInterpolator = reader.read<int32_t>();
		scaleInterpolator = reader.read<int32_t>();
	}
};
