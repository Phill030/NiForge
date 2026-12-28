#pragma once
#include "Blocks/NiObject.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiBSplineData : NiObject
{
	uint32_t numFloatControlPoints = 0;
	std::vector<float> floatControlPoints;
	uint32_t numCompactControlPoints = 0;
	std::vector<int16_t> compactControlPoints;

	NiBSplineData(Reader& reader, const NiHeader& /*header*/) : NiObject() {
		numFloatControlPoints = reader.read<uint32_t>();
		floatControlPoints.reserve(numFloatControlPoints);
		for (uint32_t i = 0; i < numFloatControlPoints; ++i) {
			floatControlPoints.push_back(reader.read<float>());
		}

		numCompactControlPoints = reader.read<uint32_t>();
		compactControlPoints.reserve(numCompactControlPoints);
		for (uint32_t i = 0; i < numCompactControlPoints; ++i) {
			compactControlPoints.push_back(reader.read<int16_t>());
		}
	}
};
