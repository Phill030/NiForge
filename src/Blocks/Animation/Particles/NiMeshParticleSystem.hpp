#pragma once
#include "NiParticleSystem.hpp"

struct NIFORGE_API NiMeshParticleSystem : NiParticleSystem
{
	NiMeshParticleSystem(Reader& reader, const NiHeader& header)
		: NiParticleSystem(reader, header) {}
};
