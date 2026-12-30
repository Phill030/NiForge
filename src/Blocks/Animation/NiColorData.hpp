#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Color4.hpp"
#include <cstdint>
#include <vector>

struct ColorKey
{
	float time = 0.0f;
	Color4 value{ 1.0f, 1.0f, 1.0f, 1.0f };
	Color4 forward{ 0.0f, 0.0f, 0.0f, 0.0f };
	Color4 backward{ 0.0f, 0.0f, 0.0f, 0.0f };
	float t = 0.0f, b = 0.0f, c = 0.0f;
};

struct NIFORGE_API NiColorData : NiObject
{
	uint32_t numKeys = 0;
	uint32_t interpolation = 0;
	std::vector<ColorKey> keys;

	NiColorData(Reader& reader, const NiHeader& /*header*/) : NiObject() {
		numKeys = reader.read<uint32_t>();
		if (numKeys == 0) return;
		interpolation = reader.read<uint32_t>();
		keys.reserve(numKeys);
		for (uint32_t i = 0; i < numKeys; ++i) {
			ColorKey k;
			k.time = reader.read<float>();
			k.value.r = reader.read<float>();
			k.value.g = reader.read<float>();
			k.value.b = reader.read<float>();
			k.value.a = reader.read<float>();
			if (interpolation == 2u) { // QUADRATIC_KEY
				k.forward.r = reader.read<float>();
				k.forward.g = reader.read<float>();
				k.forward.b = reader.read<float>();
				k.forward.a = reader.read<float>();
				k.backward.r = reader.read<float>();
				k.backward.g = reader.read<float>();
				k.backward.b = reader.read<float>();
				k.backward.a = reader.read<float>();
			}
			else if (interpolation == 3u) { // TBC_KEY
				k.t = reader.read<float>();
				k.b = reader.read<float>();
				k.c = reader.read<float>();
			}
			keys.push_back(k);
		}
	}
};
