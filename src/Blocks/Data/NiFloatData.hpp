#pragma once
#include "Blocks/NiObject.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Types/Key.hpp"
#include "Types/KeyGroup.hpp"
#include <cstdint>
#include <stdexcept>
#include <string>

struct NIFORGE_API NiFloatData : NiObject
{
	KeyGroup<float> data;
	NiFloatData(Reader& reader, const NiHeader& /*header*/) : NiObject() {
		data = KeyGroup<float>::ConstructFrom(reader);
	}
};