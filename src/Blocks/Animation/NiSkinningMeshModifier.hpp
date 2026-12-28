#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiMeshModifier.hpp"
#include "Blocks/NiBound.hpp"
#include "Types/Matrix.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiTransform
{
	Matrix<3, 3> rotation;
	Vector3 translation;
	float scale = 1.0f;

	NiTransform() = default;
	NiTransform(Reader& reader) {
		rotation = reader.readMatrix<3, 3>();
		translation = reader.read<Vector3>();
		scale = reader.read<float>();
	}
};

// Skinning mesh modifier binding an NiMesh to bone NiAVObject nodes (Gamebryo 20.6.0.0).
struct NIFORGE_API NiSkinningMeshModifier : NiMeshModifier
{
	static constexpr uint16_t USE_SOFTWARE_SKINNING = 0x0001;
	static constexpr uint16_t RECOMPUTE_BOUNDS = 0x0002;

	uint16_t flags = 0;
	int32_t skeletonRoot = -1;
	NiTransform skeletonTransform;
	uint32_t numBones = 0;
	std::vector<int32_t> bones;
	std::vector<NiTransform> boneTransforms;
	std::vector<NiBound> boneBounds;

	NiSkinningMeshModifier(Reader& reader, const NiHeader& header)
		: NiMeshModifier(reader) {
		flags = reader.read<uint16_t>();
		skeletonRoot = reader.read<int32_t>();
		skeletonTransform = NiTransform(reader);

		numBones = reader.read<uint32_t>();
		bones.reserve(numBones);
		for (uint32_t i = 0; i < numBones; ++i) {
			bones.push_back(reader.read<int32_t>());
		}

		boneTransforms.reserve(numBones);
		for (uint32_t i = 0; i < numBones; ++i) {
			boneTransforms.push_back(NiTransform(reader));
		}

		if (flags & RECOMPUTE_BOUNDS) {
			boneBounds.reserve(numBones);
			for (uint32_t i = 0; i < numBones; ++i) {
				boneBounds.push_back(NiBound(reader, header));
			}
		}
	}
};
