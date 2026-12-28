#pragma once

struct NIFORGE_API Quaternion
{
	float w, x, y, z;
	Quaternion() : w(1), x(0), y(0), z(0) {}
	Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
};