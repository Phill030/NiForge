#pragma once
#include "NiTriBasedGeom.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"

struct NIFORGE_API NiTriStrips : NiTriBasedGeom
{
	NiTriStrips(Reader& reader, const NiHeader& header) : NiTriBasedGeom(reader, header) {}
};
