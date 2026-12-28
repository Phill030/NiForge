#pragma once
#include "Blocks/NiObject.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiEvaluator : NiObject
{
	std::string avObjectName;
	std::string propertyType;
	std::string ctrlType;
	std::string ctrlId;
	std::string evaluatorId;
	uint8_t channelTypes[4]{ 0, 0, 0, 0 };

	NiEvaluator(Reader& reader, const NiHeader& header) : NiObject() {
		avObjectName = header.getIndexString(reader);
		propertyType = header.getIndexString(reader);
		ctrlType = header.getIndexString(reader);
		ctrlId = header.getIndexString(reader);
		evaluatorId = header.getIndexString(reader);
		for (int i = 0; i < 4; ++i) {
			channelTypes[i] = reader.read<uint8_t>();
		}
	}
};
