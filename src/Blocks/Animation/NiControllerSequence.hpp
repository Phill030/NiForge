#pragma once
#include "Blocks/NiObject.hpp"
#include "Blocks/Data/NiTextKeyExtraData.hpp"
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <string>
#include <vector>

struct NIFORGE_API NiControlledBlock
{
	int32_t interpolator = -1;
	int32_t controller = -1;
	std::string nodeName;
	std::string propertyType;
	std::string controllerType;
	std::string controllerId;
	std::string interpolatorId;
};

struct NIFORGE_API NiControllerSequence : NiObject
{
	std::string name;
	uint32_t numControlledBlocks = 0;
	uint32_t arrayGrowBy = 1;
	std::vector<NiControlledBlock> controlledBlocks;
	float weight = 1.0f;
	Ref<NiTextKeyExtraData> textKeys;
	uint32_t cycleType = 0;
	float frequency = 1.0f;
	float startTime = 0.0f;
	float stopTime = 0.0f;
	int32_t manager = -1;
	std::string accumRootName;
	uint32_t accumFlags = 0;

	NiControllerSequence(Reader& reader, const NiHeader& header) : NiObject() {
		name = header.getIndexString(reader);
		numControlledBlocks = reader.read<uint32_t>();
		arrayGrowBy = reader.read<uint32_t>();
		controlledBlocks.reserve(numControlledBlocks);
		for (uint32_t i = 0; i < numControlledBlocks; ++i) {
			NiControlledBlock cb;
			cb.interpolator = reader.read<int32_t>();
			cb.controller = reader.read<int32_t>();
			cb.nodeName = header.getIndexString(reader);
			cb.propertyType = header.getIndexString(reader);
			cb.controllerType = header.getIndexString(reader);
			cb.controllerId = header.getIndexString(reader);
			cb.interpolatorId = header.getIndexString(reader);
			controlledBlocks.push_back(std::move(cb));
		}
		weight = reader.read<float>();
		textKeys = Ref<NiTextKeyExtraData>(reader);
		cycleType = reader.read<uint32_t>();
		frequency = reader.read<float>();
		startTime = reader.read<float>();
		stopTime = reader.read<float>();
		manager = reader.read<int32_t>();
		accumRootName = header.getIndexString(reader);
		accumFlags = reader.read<uint32_t>();
	}
};
