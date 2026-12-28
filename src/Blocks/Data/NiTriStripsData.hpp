#pragma once
#include "Core/NiHeader.hpp"
#include "Reader.hpp"
#include "NiTriBasedGeomData.hpp"
#include <cstdint>
#include <vector>

struct NIFORGE_API NiTriStripsData : NiTriBasedGeomData
{
    uint16_t numStrips = 0;
    std::vector<uint16_t> stripLengths;
    bool hasPoints = false;
    std::vector<std::vector<uint16_t>> points;

    NiTriStripsData(Reader& reader, const NiHeader& header) : NiTriBasedGeomData(reader, header) {
        numStrips = reader.read<uint16_t>();
        stripLengths.reserve(numStrips);
        for (uint16_t i = 0; i < numStrips; ++i) {
            stripLengths.push_back(reader.read<uint16_t>());
        }

        hasPoints = reader.read<bool>();
        if (hasPoints) {
            points.resize(numStrips);
            for (uint16_t i = 0; i < numStrips; ++i) {
                points[i].reserve(stripLengths[i]);
                for (uint16_t j = 0; j < stripLengths[i]; ++j) {
                    points[i].push_back(reader.read<uint16_t>());
                }
            }
        }
    }
};
