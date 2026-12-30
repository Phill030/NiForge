#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Vector3.hpp"
#include "Types/Color4.hpp"
#include "Types/Quaternion.hpp"
#include <cstdint>
#include <vector>

struct NiPSysParticleInfo
{
	Vector3 velocity{ 0.0f, 0.0f, 0.0f };
	float age = 0.0f;
	float lifeSpan = 0.0f;
	float lastUpdate = 0.0f;
	uint16_t spawnGeneration = 0;
	uint16_t code = 0;
};

struct NIFORGE_API NiPSysData : NiObject
{
	uint16_t numVertices = 0;
	uint16_t numActive = 0;
	Vector3 center{ 0.0f, 0.0f, 0.0f };
	float radius = 0.0f;
	std::vector<Vector3> vertices;
	std::vector<Color4> vertexColors;
	std::vector<float> radii;
	std::vector<float> sizes;
	std::vector<Quaternion> rotations;
	std::vector<float> rotationAngles;
	std::vector<Vector3> rotationAxes;
	std::vector<NiPSysParticleInfo> particleInfo;
	std::vector<float> rotationSpeeds;
	uint16_t numAddedParticles = 0;
	uint16_t addedParticlesBase = 0;

	NiPSysData(Reader& reader, const NiHeader& /*header*/) : NiObject() {
		reader.read<int32_t>(); // groupId
		numVertices = reader.read<uint16_t>();
		reader.read<uint8_t>(); // keepFlags
		reader.read<uint8_t>(); // compressFlags
		bool hasVerts = reader.read<uint8_t>() != 0;
		if (hasVerts) {
			vertices.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) {
				Vector3 v;
				v.x = reader.read<float>();
				v.y = reader.read<float>();
				v.z = reader.read<float>();
				vertices.push_back(v);
			}
		}
		uint16_t dataFlags = reader.read<uint16_t>();
		bool hasNormals = reader.read<uint8_t>() != 0;
		if (hasNormals) {
			reader.read(static_cast<uint32_t>(numVertices) * 12u);
		}
		center.x = reader.read<float>();
		center.y = reader.read<float>();
		center.z = reader.read<float>();
		radius = reader.read<float>();
		bool hasVertColors = reader.read<uint8_t>() != 0;
		if (hasVertColors) {
			vertexColors.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) {
				Color4 c;
				c.r = reader.read<float>();
				c.g = reader.read<float>();
				c.b = reader.read<float>();
				c.a = reader.read<float>();
				vertexColors.push_back(c);
			}
		}
		uint16_t numUVSets = dataFlags & 0x3Fu;
		if (numUVSets > 0) {
			reader.read(static_cast<uint32_t>(numVertices) * 8u * numUVSets);
		}
		reader.read<uint16_t>(); // consistencyFlags
		reader.read<int32_t>();  // additionalData ref

		// NiParticlesData
		if (reader.read<uint8_t>() != 0) {
			radii.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) radii.push_back(reader.read<float>());
		}
		numActive = reader.read<uint16_t>();
		if (reader.read<uint8_t>() != 0) {
			sizes.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) sizes.push_back(reader.read<float>());
		}
		if (reader.read<uint8_t>() != 0) {
			rotations.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) {
				Quaternion q;
				q.w = reader.read<float>();
				q.x = reader.read<float>();
				q.y = reader.read<float>();
				q.z = reader.read<float>();
				rotations.push_back(q);
			}
		}
		if (reader.read<uint8_t>() != 0) {
			rotationAngles.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) rotationAngles.push_back(reader.read<float>());
		}
		if (reader.read<uint8_t>() != 0) {
			rotationAxes.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) {
				Vector3 ax;
				ax.x = reader.read<float>();
				ax.y = reader.read<float>();
				ax.z = reader.read<float>();
				rotationAxes.push_back(ax);
			}
		}

		// NiPSysData (20.3.0.9): particleInfo[numVertices] (28 bytes each), hasRotSpeeds, rotSpeeds, numAdded, addedBase
		particleInfo.reserve(numVertices);
		for (uint16_t i = 0; i < numVertices; ++i) {
			NiPSysParticleInfo info;
			info.velocity.x = reader.read<float>();
			info.velocity.y = reader.read<float>();
			info.velocity.z = reader.read<float>();
			info.age = reader.read<float>();
			info.lifeSpan = reader.read<float>();
			info.lastUpdate = reader.read<float>();
			info.spawnGeneration = reader.read<uint16_t>();
			info.code = reader.read<uint16_t>();
			particleInfo.push_back(info);
		}
		bool hasRotSpeeds = reader.read<uint8_t>() != 0;
		if (hasRotSpeeds) {
			rotationSpeeds.reserve(numVertices);
			for (uint16_t i = 0; i < numVertices; ++i) rotationSpeeds.push_back(reader.read<float>());
		}
		numAddedParticles = reader.read<uint16_t>();
		addedParticlesBase = reader.read<uint16_t>();
	}
};
