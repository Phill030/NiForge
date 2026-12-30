#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiAvObject.hpp"
#include <cstdint>
#include <string>
#include <vector>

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
