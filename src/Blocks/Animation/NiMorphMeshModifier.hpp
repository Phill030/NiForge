#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiMeshModifier.hpp"
#include <cstdint>
#include <string>
#include <vector>

struct NIFORGE_API MorphElement
{
	std::string semanticName;
	uint32_t semanticIndex = 0;
	uint32_t normalizeFlags = 0;
};

struct NIFORGE_API NiMorphMeshModifier : NiMeshModifier
{
	uint8_t flags = 0;
	uint16_t numTargets = 0;
	uint32_t numElements = 0;
	std::vector<MorphElement> elements;

	NiMorphMeshModifier(Reader& reader, const NiHeader& header)
		: NiMeshModifier(reader) {
		flags = reader.read<uint8_t>();
		numTargets = reader.read<uint16_t>();
		numElements = reader.read<uint32_t>();
		elements.reserve(numElements);
		for (uint32_t i = 0; i < numElements; ++i) {
			MorphElement elem;
			elem.semanticName = header.getIndexString(reader);
			elem.semanticIndex = reader.read<uint32_t>();
			elem.normalizeFlags = reader.read<uint32_t>();
			elements.push_back(std::move(elem));
		}
	}
};
