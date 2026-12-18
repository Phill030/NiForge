#pragma once
#include "Core/NiHeader.hpp"
#include "Core/NiVersion.hpp"
#include "Reader.hpp"
#include "NiDynamicEffect.hpp"
#include "NiSourceTexture.hpp"
#include "Types/Matrix.hpp"
#include "Types/Vector3.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <optional>

enum class NIFORGE_API TexFilterMode : uint32_t
{
	FILTER_NEAREST = 0,
	FILTER_BILERP = 1,
	FILTER_TRILERP = 2,
	FILTER_NEAREST_MIPNEAREST = 3,
	FILTER_NEAREST_MIPLERP = 4,
	FILTER_BILERP_MIPNEAREST = 5,
	FILTER_ANISOTROPIC = 6
};

enum class NIFORGE_API TexClampMode : uint32_t
{
	CLAMP_S_CLAMP_T = 0,
	CLAMP_S_WRAP_T = 1,
	WRAP_S_CLAMP_T = 2,
	WRAP_S_WRAP_T = 3
};

enum class NIFORGE_API TextureEffectType : uint32_t
{
	PROJECTED_LIGHT = 0,
	PROJECTED_SHADOW = 1,
	ENVIRONMENT_MAP = 2,
	FOG_MAP = 3
};

enum class NIFORGE_API CoordGenType : uint32_t
{
	CG_WORLD_PARALLEL = 0,
	CG_WORLD_PERSPECTIVE = 1,
	CG_SPHERE_MAP = 2,
	CG_SPECULAR_CUBE_MAP = 3,
	CG_DIFFUSE_CUBE_MAP = 4
};

struct NIFORGE_API NiPlane
{
	Vector3 normal;
	float constant = 0.0f;
};

// Represents an effect that uses projected textures such as projected lights (gobos), environment maps, and fog maps.
struct NIFORGE_API NiTextureEffect : NiDynamicEffect
{
	Matrix<3, 3> modelProjectionMatrix;
	Vector3 modelProjectionTransform;
	TexFilterMode textureFiltering;
	std::optional<uint16_t> maxAnisotropy;
	TexClampMode textureClamping;
	TextureEffectType textureType;
	CoordGenType coordGenType;
	Ref<NiSourceTexture> sourceTexture;
	uint8_t enablePlane;
	NiPlane plane;

	NiTextureEffect(Reader& reader, const NiHeader& header)
		: NiDynamicEffect(reader, header) {
		modelProjectionMatrix = reader.readMatrix<3, 3>();
		modelProjectionTransform = reader.read<Vector3>();
		textureFiltering = static_cast<TexFilterMode>(reader.read<uint32_t>());
		if (header.version >= NiVersion(20, 5, 0, 4)) {
			maxAnisotropy = reader.read<uint16_t>();
		}
		textureClamping = static_cast<TexClampMode>(reader.read<uint32_t>());
		textureType = static_cast<TextureEffectType>(reader.read<uint32_t>());
		coordGenType = static_cast<CoordGenType>(reader.read<uint32_t>());
		sourceTexture = Ref<NiSourceTexture>(reader);
		enablePlane = reader.read<uint8_t>();
		plane.normal = reader.read<Vector3>();
		plane.constant = reader.read<float>();
	}
};
