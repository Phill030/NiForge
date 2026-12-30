#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "Blocks/NiObject.hpp"
#include "Types/Vector3.hpp"
#include <cstdint>
#include <string>

struct NIFORGE_API NiPSEmitter : NiObject
{
	std::string name;
	float speed = 0.0f;
	float speedVar = 0.0f;
	float declination = 0.0f;
	float declinationVar = 0.0f;
	float planarAngle = 0.0f;
	float planarAngleVar = 0.0f;
	uint8_t initialColorR = 255, initialColorG = 255, initialColorB = 255, initialColorA = 255;
	float lifeSpan = 0.0f;
	float lifeSpanVar = 0.0f;
	float initialRadius = 1.0f;
	float radiusVar = 0.0f;
	float rotSpeed = 0.0f;
	float rotSpeedVar = 0.0f;
	float rotAngle = 0.0f;
	float rotAngleVar = 0.0f;
	float initialSize = 1.0f;
	float sizeVar = 0.0f;
	float initialRotSpeed = 0.0f;
	uint8_t randomRotSpeedSign = 0;
	uint8_t randomInitialAxis = 1;

	NiPSEmitter(Reader& reader, const NiHeader& header) {
		name = header.getIndexString(reader);
		speed = reader.read<float>();
		speedVar = reader.read<float>();
		declination = reader.read<float>();
		declinationVar = reader.read<float>();
		planarAngle = reader.read<float>();
		planarAngleVar = reader.read<float>();
		initialColorR = reader.read<uint8_t>();
		initialColorG = reader.read<uint8_t>();
		initialColorB = reader.read<uint8_t>();
		initialColorA = reader.read<uint8_t>();
		lifeSpan = reader.read<float>();
		lifeSpanVar = reader.read<float>();
		initialRadius = reader.read<float>();
		radiusVar = reader.read<float>();
		rotSpeed = reader.read<float>();
		rotSpeedVar = reader.read<float>();
		rotAngle = reader.read<float>();
		rotAngleVar = reader.read<float>();
		initialSize = reader.read<float>();
		sizeVar = reader.read<float>();
		initialRotSpeed = reader.read<float>();
		randomRotSpeedSign = reader.read<uint8_t>();
		randomInitialAxis = reader.read<uint8_t>();
	}
};

struct NIFORGE_API NiPSVolumeEmitter : NiPSEmitter
{
	int32_t emitterObject = -1;

	NiPSVolumeEmitter(Reader& reader, const NiHeader& header)
		: NiPSEmitter(reader, header) {
		emitterObject = reader.read<int32_t>();
	}
};

struct NIFORGE_API NiPSBoxEmitter : NiPSVolumeEmitter
{
	Vector3 boxSize;

	NiPSBoxEmitter(Reader& reader, const NiHeader& header)
		: NiPSVolumeEmitter(reader, header) {
		boxSize = reader.read<Vector3>();
	}
};
