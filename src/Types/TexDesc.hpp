#pragma once
#include "Blocks/NiSourceTexture.hpp"
#include "Core/NiHeader.hpp"
#include "Core/NiVersion.hpp"
#include "Reader.hpp"
#include "Ref.hpp"
#include "TexCoord.hpp"
#include <cstdint>
#include <optional>

#define ExcludeVersion(ver) if (header.version !=  ver)

enum class NIFORGE_API TransformMethod : uint32_t
{
	TM_MayaDeprecated = 0, // Center * Rotation * Back * Translate * Scale
	TM_Max = 1, // Center * Scale * Rotation * Translate * Back
	TM_Maya = 2  // Center * Rotation * Back * FromMaya * Translate * Scale
};

struct NIFORGE_API TextureTransform
{
public:
	TexCoord translation;
	TexCoord scale;
	float rotation;
	TransformMethod method;
	TexCoord center;
	TextureTransform(Reader& reader, const NiHeader& header) {
		translation = reader.read<TexCoord>();
		scale = reader.read<TexCoord>();
		rotation = reader.read<float>();
		method = static_cast<TransformMethod>(reader.read<uint32_t>());
		center = reader.read<TexCoord>();
	}

};

struct NIFORGE_API TexDesc
{
public:
	Ref<NiSourceTexture> source; // Reference to a NiSourceTexture block
	uint16_t flags;

	// NOT IN EVERY VERSION 
	std::optional<uint16_t> maxAnisotropy;

	bool hasTextureTransform;
	std::optional<TextureTransform> textureTransform;

	TexDesc(Reader& reader, const NiHeader& header) : source(Ref<NiSourceTexture>(reader)) {
		flags = reader.read<uint16_t>();

		if (header.version >= NiVersion(20, 5, 0, 4))
			maxAnisotropy = reader.read<uint16_t>();

		hasTextureTransform = reader.read<bool>();
		if (hasTextureTransform)
			textureTransform = TextureTransform(reader, header);
	}
};