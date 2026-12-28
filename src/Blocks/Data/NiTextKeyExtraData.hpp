#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiExtraData.hpp"
#include <cstdint>
#include <string>
#include <vector>

struct NIFORGE_API NiTextKey
{
	float time = 0.0f;
	std::string value;
};

// Extra data storing timestamped textual notes (e.g. animation start/end, sound triggers).
struct NIFORGE_API NiTextKeyExtraData : NiExtraData
{
	uint32_t numTextKeys = 0;
	std::vector<NiTextKey> textKeys;

	NiTextKeyExtraData(Reader& reader, const NiHeader& header)
		: NiExtraData(reader, header) {
		numTextKeys = reader.read<uint32_t>();
		textKeys.reserve(numTextKeys);
		for (uint32_t i = 0; i < numTextKeys; ++i) {
			NiTextKey key;
			key.time = reader.read<float>();
			key.value = header.getIndexString(reader);
			textKeys.push_back(std::move(key));
		}
	}
};
