#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiFloatInterpController.hpp"
#include "NiTextureTransformController.hpp"
#include "Blocks/NiSourceTexture.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiFlipController : NiFloatInterpController
{
	TexType textureSlot = TexType::BASE_MAP;
	uint32_t numSources = 0;
	std::vector<Ref<NiSourceTexture>> sources;

	NiFlipController(Reader& reader, const NiHeader& /*header*/)
		: NiFloatInterpController(reader) {
		textureSlot = static_cast<TexType>(reader.read<uint32_t>());
		numSources = reader.read<uint32_t>();
		sources.reserve(numSources);
		for (uint32_t i = 0; i < numSources; ++i) {
			sources.push_back(Ref<NiSourceTexture>(reader));
		}
	}
};
