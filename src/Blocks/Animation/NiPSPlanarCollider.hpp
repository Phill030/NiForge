#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiPSCollider : NiObject
{
	uint32_t type = 0;
	uint8_t active = 1;
	float bounce = 1.0f;
	uint8_t spawnOnCollide = 0;
	uint8_t dieOnCollide = 0;
	int32_t spawner = -1;
	int32_t colliderObject = -1;

	NiPSCollider(Reader& reader, const NiHeader& /*header*/) {
		type = reader.read<uint32_t>();
		active = reader.read<uint8_t>();
		bounce = reader.read<float>();
		spawnOnCollide = reader.read<uint8_t>();
		dieOnCollide = reader.read<uint8_t>();
		spawner = reader.read<int32_t>();
		colliderObject = reader.read<int32_t>();
	}
};

struct NIFORGE_API NiPSPlanarCollider : NiPSCollider
{
	float width = 0.0f;
	float height = 0.0f;
	Vector3 xAxis;
	Vector3 yAxis;

	NiPSPlanarCollider(Reader& reader, const NiHeader& header)
		: NiPSCollider(reader, header) {
		width = reader.read<float>();
		height = reader.read<float>();
		xAxis = reader.read<Vector3>();
		yAxis = reader.read<Vector3>();
	}
};
