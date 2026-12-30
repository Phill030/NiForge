#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSBoxEmitter.hpp"

struct NIFORGE_API NiPSCylinderEmitter : NiPSVolumeEmitter
{
	float emitterRadius = 0.0f;
	float emitterHeight = 0.0f;

	NiPSCylinderEmitter(Reader& reader, const NiHeader& header)
		: NiPSVolumeEmitter(reader, header) {
		emitterRadius = reader.read<float>();
		emitterHeight = reader.read<float>();
	}
};
