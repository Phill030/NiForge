#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiAvObject.hpp"
#include <cstdint>

struct NIFORGE_API NiCamera : NiAvObject
{
	uint16_t cameraFlags = 0;
	float frustumLeft = -0.9f;
	float frustumRight = 0.9f;
	float frustumTop = 0.675f;
	float frustumBottom = -0.675f;
	float frustumNear = 1.0f;
	float frustumFar = 5000.0f;
	bool useOrthographicProjection = false;
	float viewportLeft = 0.0f;
	float viewportRight = 1.0f;
	float viewportTop = 1.0f;
	float viewportBottom = 0.0f;
	float lodAdjust = 1.0f;
	int32_t scene = -1;
	uint32_t numScreenPolygons = 0;
	uint32_t numScreenTextures = 0;

	NiCamera(Reader& reader, const NiHeader& header) : NiAvObject(reader, header) {
		if (header.version >= 0x0A010000u) { // >= 10.1.0.0
			cameraFlags = reader.read<uint16_t>();
		}
		frustumLeft = reader.read<float>();
		frustumRight = reader.read<float>();
		frustumTop = reader.read<float>();
		frustumBottom = reader.read<float>();
		frustumNear = reader.read<float>();
		frustumFar = reader.read<float>();
		if (header.version >= 0x0A010000u) {
			useOrthographicProjection = reader.read<uint8_t>() != 0;
		}
		viewportLeft = reader.read<float>();
		viewportRight = reader.read<float>();
		viewportTop = reader.read<float>();
		viewportBottom = reader.read<float>();
		lodAdjust = reader.read<float>();
		scene = reader.read<int32_t>();
		numScreenPolygons = reader.read<uint32_t>();
		numScreenTextures = reader.read<uint32_t>();
	}
};
