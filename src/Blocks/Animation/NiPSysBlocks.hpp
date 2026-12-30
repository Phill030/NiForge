#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiAvObject.hpp"
#include "Blocks/NiObject.hpp"
#include "Blocks/Animation/NiTimeController.hpp"
#include "Blocks/Animation/NiSingleInterpController.hpp"
#include "Types/Vector3.hpp"
#include "Types/Color4.hpp"
#include "Types/Quaternion.hpp"
#include <cstdint>
#include <string>
#include <vector>

// 1. NiMultiTargetTransformController
struct NIFORGE_API NiMultiTargetTransformController : NiTimeController
{
	uint16_t numExtraTargets = 0;
	std::vector<int32_t> extraTargets;

	NiMultiTargetTransformController(Reader& reader, const NiHeader& /*header*/)
		: NiTimeController(reader) {
		numExtraTargets = reader.read<uint16_t>();
		extraTargets.reserve(numExtraTargets);
		for (uint16_t i = 0; i < numExtraTargets; ++i) {
			extraTargets.push_back(reader.read<int32_t>());
		}
	}
};

// 2. NiPSysModifier (base class, 13 bytes)
struct NIFORGE_API NiPSysModifier : NiObject
{
	std::string name;
	uint32_t order = 0;
	int32_t target = -1;
	bool active = true;

	NiPSysModifier(Reader& reader, const NiHeader& header)
		: NiObject()
		, name(header.getIndexString(reader))
		, order(reader.read<uint32_t>())
		, target(reader.read<int32_t>())
		, active(reader.read<uint8_t>() != 0) {
	}
};

// 3. NiPSysPositionModifier (13 bytes)
struct NIFORGE_API NiPSysPositionModifier : NiPSysModifier
{
	NiPSysPositionModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {}
};

// 4. NiPSysBoundUpdateModifier (15 bytes)
struct NIFORGE_API NiPSysBoundUpdateModifier : NiPSysModifier
{
	uint16_t updateSkip = 0;

	NiPSysBoundUpdateModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, updateSkip(reader.read<uint16_t>()) {}
};

// 5. NiPSysColorModifier (17 bytes)
struct NIFORGE_API NiPSysColorModifier : NiPSysModifier
{
	int32_t data = -1;

	NiPSysColorModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, data(reader.read<int32_t>()) {}
};

// 6. NiPSysAgeDeathModifier (18 bytes)
struct NIFORGE_API NiPSysAgeDeathModifier : NiPSysModifier
{
	bool spawnOnDeath = false;
	int32_t spawnModifier = -1;

	NiPSysAgeDeathModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header)
		, spawnOnDeath(reader.read<uint8_t>() != 0)
		, spawnModifier(reader.read<int32_t>()) {}
};

// 7. NiPSysSpawnModifier (39 bytes)
struct NIFORGE_API NiPSysSpawnModifier : NiPSysModifier
{
	uint16_t numSpawnGenerations = 0;
	float percentageSpawned = 1.0f;
	uint16_t minNumToSpawn = 1;
	uint16_t maxNumToSpawn = 1;
	float spawnSpeedChaos = 0.0f;
	float spawnDirChaos = 0.0f;
	float lifeSpan = 0.0f;
	float lifeSpanVariation = 0.0f;

	NiPSysSpawnModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		numSpawnGenerations = reader.read<uint16_t>();
		percentageSpawned = reader.read<float>();
		minNumToSpawn = reader.read<uint16_t>();
		maxNumToSpawn = reader.read<uint16_t>();
		spawnSpeedChaos = reader.read<float>();
		spawnDirChaos = reader.read<float>();
		lifeSpan = reader.read<float>();
		lifeSpanVariation = reader.read<float>();
	}
};

// 8. NiPSysRotationModifier (43 bytes)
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

// 9. NiPSysGravityModifier (49 bytes)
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

// 10. NiPSysEmitter (base, 69 bytes)
struct NIFORGE_API NiPSysEmitter : NiPSysModifier
{
	float speed = 0.0f;
	float speedVariation = 0.0f;
	float declination = 0.0f;
	float declinationVariation = 0.0f;
	float planarAngle = 0.0f;
	float planarAngleVariation = 0.0f;
	Color4 initialColor{ 1.0f, 1.0f, 1.0f, 1.0f };
	float initialRadius = 1.0f;
	float radiusVariation = 0.0f;
	float lifeSpan = 1.0f;
	float lifeSpanVariation = 0.0f;

	NiPSysEmitter(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		speed = reader.read<float>();
		speedVariation = reader.read<float>();
		declination = reader.read<float>();
		declinationVariation = reader.read<float>();
		planarAngle = reader.read<float>();
		planarAngleVariation = reader.read<float>();
		initialColor.r = reader.read<float>();
		initialColor.g = reader.read<float>();
		initialColor.b = reader.read<float>();
		initialColor.a = reader.read<float>();
		initialRadius = reader.read<float>();
		radiusVariation = reader.read<float>();
		lifeSpan = reader.read<float>();
		lifeSpanVariation = reader.read<float>();
	}
};

// 11. NiPSysMeshEmitter (97 bytes)
struct NIFORGE_API NiPSysMeshEmitter : NiPSysEmitter
{
	uint32_t numEmitterMeshes = 0;
	std::vector<int32_t> emitterMeshes;
	uint32_t initialVelocityType = 0;
	uint32_t emissionType = 0;
	Vector3 emissionAxis{ 1.0f, 0.0f, 0.0f };

	NiPSysMeshEmitter(Reader& reader, const NiHeader& header)
		: NiPSysEmitter(reader, header) {
		numEmitterMeshes = reader.read<uint32_t>();
		emitterMeshes.reserve(numEmitterMeshes);
		for (uint32_t i = 0; i < numEmitterMeshes; ++i) {
			emitterMeshes.push_back(reader.read<int32_t>());
		}
		initialVelocityType = reader.read<uint32_t>();
		emissionType = reader.read<uint32_t>();
		emissionAxis.x = reader.read<float>();
		emissionAxis.y = reader.read<float>();
		emissionAxis.z = reader.read<float>();
	}
};

// 12. NiPSysUpdateCtlr (26 bytes)
struct NIFORGE_API NiPSysUpdateCtlr : NiTimeController
{
	NiPSysUpdateCtlr(Reader& reader, const NiHeader& /*header*/)
		: NiTimeController(reader) {}
};

// 13. NiPSysEmitterCtlr (38 bytes)
struct NIFORGE_API NiPSysEmitterCtlr : NiSingleInterpController
{
	std::string modifierName;
	int32_t visibilityInterpolator = -1;

	NiPSysEmitterCtlr(Reader& reader, const NiHeader& header)
		: NiSingleInterpController(reader)
		, modifierName(header.getIndexString(reader))
		, visibilityInterpolator(reader.read<int32_t>()) {}
};

// 14. NiParticleSystem (144 bytes for 4 properties, 8 modifiers)
struct NIFORGE_API NiParticleSystem : NiAvObject
{
	int32_t data = -1;
	int32_t skinInstance = -1;
	uint32_t numMaterials = 0;
	std::vector<std::string> materials;
	std::vector<int32_t> materialExtraData;
	int32_t activeMaterial = -1;
	bool defaultMatNeedsUpdate = false;
	bool worldSpace = true;
	uint32_t numModifiers = 0;
	std::vector<int32_t> modifiers;

	NiParticleSystem(Reader& reader, const NiHeader& header) : NiAvObject(reader, header) {
		data = reader.read<int32_t>();
		skinInstance = reader.read<int32_t>();
		numMaterials = reader.read<uint32_t>();
		materials.reserve(numMaterials);
		materialExtraData.reserve(numMaterials);
		for (uint32_t i = 0; i < numMaterials; ++i) {
			materials.push_back(header.getIndexString(reader));
			materialExtraData.push_back(reader.read<int32_t>());
		}
		activeMaterial = reader.read<int32_t>();
		defaultMatNeedsUpdate = reader.read<uint8_t>() != 0;
		worldSpace = reader.read<uint8_t>() != 0;
		numModifiers = reader.read<uint32_t>();
		modifiers.reserve(numModifiers);
		for (uint32_t i = 0; i < numModifiers; ++i) {
			modifiers.push_back(reader.read<int32_t>());
		}
	}
};

// 15. NiPSysData (verified byte-exact for 20.3.0.9)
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

// 16. NiPSysBoxEmitter (85 bytes — inherits NiPSysVolumeEmitter: emitterObject + width, height, depth)
struct NIFORGE_API NiPSysBoxEmitter : NiPSysEmitter
{
	int32_t emitterObject = -1;
	float width = 0.0f;
	float height = 0.0f;
	float depth = 0.0f;

	NiPSysBoxEmitter(Reader& reader, const NiHeader& header)
		: NiPSysEmitter(reader, header) {
		emitterObject = reader.read<int32_t>();
		width = reader.read<float>();
		height = reader.read<float>();
		depth = reader.read<float>();
	}
};

// 17. NiPSysGrowFadeModifier (25 bytes)
struct NIFORGE_API NiPSysGrowFadeModifier : NiPSysModifier
{
	float growTime = 0.0f;
	uint16_t growGeneration = 0;
	float fadeTime = 0.0f;
	uint16_t fadeGeneration = 0;

	NiPSysGrowFadeModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		growTime = reader.read<float>();
		growGeneration = reader.read<uint16_t>();
		fadeTime = reader.read<float>();
		fadeGeneration = reader.read<uint16_t>();
	}
};

// 18. NiPSysMeshUpdateModifier (21 bytes for 1 mesh)
struct NIFORGE_API NiPSysMeshUpdateModifier : NiPSysModifier
{
	uint32_t numMeshes = 0;
	std::vector<int32_t> meshes;

	NiPSysMeshUpdateModifier(Reader& reader, const NiHeader& header)
		: NiPSysModifier(reader, header) {
		numMeshes = reader.read<uint32_t>();
		meshes.reserve(numMeshes);
		for (uint32_t i = 0; i < numMeshes; ++i) {
			meshes.push_back(reader.read<int32_t>());
		}
	}
};

// 19. NiMeshParticleSystem (inherits NiParticleSystem directly in 20.3.0.9)
struct NIFORGE_API NiMeshParticleSystem : NiParticleSystem
{
	NiMeshParticleSystem(Reader& reader, const NiHeader& header)
		: NiParticleSystem(reader, header) {}
};

// 20. NiMeshPSysData (inherits NiPSysData + pool info + particleMeshes node ref)
struct NIFORGE_API NiMeshPSysData : NiPSysData
{
	uint32_t defaultPoolSize = 0;
	bool fillPoolsOnLoad = false;
	uint32_t numGenerations = 0;
	std::vector<uint32_t> generationPoolSize;
	int32_t particleMeshes = -1;

	NiMeshPSysData(Reader& reader, const NiHeader& header)
		: NiPSysData(reader, header) {
		defaultPoolSize = reader.read<uint32_t>();
		fillPoolsOnLoad = reader.read<uint8_t>() != 0;
		numGenerations = reader.read<uint32_t>();
		generationPoolSize.reserve(numGenerations);
		for (uint32_t i = 0; i < numGenerations; ++i) {
			generationPoolSize.push_back(reader.read<uint32_t>());
		}
		particleMeshes = reader.read<int32_t>();
	}
};
