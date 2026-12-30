#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiPSBoxEmitter.hpp"

struct NIFORGE_API NiPSSphereEmitter : NiPSVolumeEmitter
{
	float emitterRadius = 0.0f;

	NiPSSphereEmitter(Reader& reader, const NiHeader& header)
		: NiPSVolumeEmitter(reader, header) {
		emitterRadius = reader.read<float>();
	}
};
