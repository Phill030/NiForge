#pragma once
#include "Blocks/NiObject.hpp"
#include "Blocks/Data/NiTextKeyExtraData.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <string>
#include <vector>

struct NIFORGE_API NiSequenceData : NiObject
{
	std::string name;
	uint32_t numEvaluators = 0;
	std::vector<int32_t> evaluators;
	Ref<NiTextKeyExtraData> textKeys;
	float duration = 0.0f;
	uint32_t cycleType = 0;
	float frequency = 1.0f;
	std::string accumRootName;
	uint32_t accumFlags = 0;

	NiSequenceData(Reader& reader, const NiHeader& header) : NiObject() {
		name = header.getIndexString(reader);
		numEvaluators = reader.read<uint32_t>();
		evaluators.reserve(numEvaluators);
		for (uint32_t i = 0; i < numEvaluators; ++i) {
			evaluators.push_back(reader.read<int32_t>());
		}
		textKeys = Ref<NiTextKeyExtraData>(reader);
		duration = reader.read<float>();
		cycleType = reader.read<uint32_t>();
		frequency = reader.read<float>();
		accumRootName = header.getIndexString(reader);
		accumFlags = reader.read<uint32_t>();
	}
};
