#pragma once
#include "NiPSysEmitter.hpp"
#include <cstdint>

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
