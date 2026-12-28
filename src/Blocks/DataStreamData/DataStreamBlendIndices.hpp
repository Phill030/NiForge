#pragma once
#include "DataStreamData.hpp"
#include <array>
#include <cstdint>
#include <vector>

struct NIFORGE_API DataStreamBlendIndices : DataStreamData
{
	using value_type = std::array<uint16_t, 4>;
	std::vector<value_type> values;
	uint32_t index = 0;
};
