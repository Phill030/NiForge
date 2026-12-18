#include "Blocks/Controller/NiMorphWeightsController.hpp"
#include "Blocks/Controller/NiTextureTransformController.hpp"
#include "Blocks/Controller/NiTransformController.hpp"
#include "Blocks/Data/NiBooleanExtraData.hpp"
#include "Blocks/Data/NiColorExtraData.hpp"
#include "Blocks/Data/NiFloatData.hpp"
#include "Blocks/Data/NiIntegerExtraData.hpp"
#include "Blocks/Data/NiIntegersExtraData.hpp"
#include "Blocks/Data/NiPixelData.hpp"
#include "Blocks/Data/NiPersistentSrcTextureRendererData.hpp"
#include "Blocks/Data/NiStringExtraData.hpp"
#include "Blocks/Data/NiTriShapeData.hpp"
#include "Blocks/Data/NiFloatExtraData.hpp"
#include "Blocks/Data/NiTransformData.hpp"
#include "Blocks/Data/NiPosData.hpp"
#include "Blocks/Data/NiBoolData.hpp"
#include "Blocks/DataStreamData/DataStreamColor.hpp"
#include "Blocks/DataStreamData/DataStreamData.hpp"
#include "Blocks/DataStreamData/DataStreamIndex.hpp"
#include "Blocks/DataStreamData/DataStreamMorphPosition.hpp"
#include "Blocks/DataStreamData/DataStreamNormal.hpp"
#include "Blocks/DataStreamData/DataStreamPosition.hpp"
#include "Blocks/DataStreamData/DataStreamTexCoord.hpp"
#include "Blocks/NiAmbientLight.hpp"
#include "Blocks/NiBillboardNode.hpp"
#include "Blocks/NiDataStream.hpp"
#include "Blocks/NiDirectionalLight.hpp"
#include "Blocks/NiFloatInterpolator.hpp"
#include "Blocks/NiLight.hpp"
#include "Blocks/NiMesh.hpp"
#include "Blocks/NiNode.hpp"
#include "Blocks/NiObject.hpp"
#include "Blocks/NiPointLight.hpp"
#include "Blocks/NiSortAdjustNode.hpp"
#include "Blocks/NiSourceCubeMap.hpp"
#include "Blocks/NiSourceTexture.hpp"
#include "Blocks/NiTextureEffect.hpp"
#include "Blocks/NiTriShape.hpp"
#include "Blocks/NiTransformInterpolator.hpp"
#include "Blocks/NiPathInterpolator.hpp"
#include "Blocks/Property/NiAlphaProperty.hpp"
#include "Blocks/Property/NiMaterialProperty.hpp"
#include "Blocks/Property/NiSpecularProperty.hpp"
#include "Blocks/Property/NiStencilProperty.hpp"
#include "Blocks/Property/NiTexturingProperty.hpp"
#include "Blocks/Property/NiVertexColorProperty.hpp"
#include "Blocks/Property/NiZBufferProperty.hpp"
#include "NiFile.hpp"
#include "NiHeader.hpp"
#include "Reader.hpp"
#include "Types/Color4.hpp"
#include "Types/TexCoord.hpp"
#include "Types/Vector3.hpp"
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <ios>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

static size_t getComponentFormatSize(ComponentFormat format) {
    uint32_t val = static_cast<uint32_t>(format);
    uint32_t count = (val >> 16) & 0xFF;
    uint32_t elemSize = (val >> 8) & 0xFF;
    if (count > 0 && elemSize > 0) {
        return static_cast<size_t>(count) * elemSize;
    }
    switch (format) {
        case ComponentFormat::F_FLOAT32_3: return 12;
        case ComponentFormat::F_FLOAT32_2: return 8;
        case ComponentFormat::F_FLOAT32_1: return 4;
        case ComponentFormat::F_FLOAT32_4: return 16;
        case ComponentFormat::F_UINT16_1:
        case ComponentFormat::F_INT16_1:
        case ComponentFormat::F_NORMINT16_1:
        case ComponentFormat::F_NORMUINT16_1:
        case ComponentFormat::F_FLOAT16_1: return 2;
        case ComponentFormat::F_UINT32_1:
        case ComponentFormat::F_INT32_1:
        case ComponentFormat::F_FLOAT16_2: return 4;
        case ComponentFormat::F_NORMUINT8_4_BGRA:
        case ComponentFormat::F_NORMUINT8_4:
        case ComponentFormat::F_NORMINT8_4:
        case ComponentFormat::F_UINT8_4:
        case ComponentFormat::F_INT8_4: return 4;
        default: return 0;
    }
}



std::string getReadableText(const std::string& input) {
    std::string result;
    for (unsigned char c : input) {
        if (!isprint(c))
            break;
        result += c;
    }
    return result;
}

static const std::unordered_map<std::string, std::function<std::shared_ptr<NiObject>(Reader&, NiHeader&)>> factories = {
            {"NiNode", [](Reader& r, NiHeader& h) { return std::make_shared<NiNode>(r, h); }},
            {"NiZBufferProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiZBufferProperty>(r, h); }},
            {"NiVertexColorProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiVertexColorProperty>(r, h); }},
            {"NiMesh", [](Reader& r, NiHeader& h) { return std::make_shared<NiMesh>(r, h); }},
            {"NiTexturingProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiTexturingProperty>(r, h); }},
            {"NiStringExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiStringExtraData>(r, h); }},
            {"NiMaterialProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiMaterialProperty>(r, h); }},
            {"NiDataStream", [](Reader& r, NiHeader& h) { return std::make_shared<NiDataStream>(r, h); }},
            {"NiSourceTexture", [](Reader& r, NiHeader& h) { return std::make_shared<NiSourceTexture>(r, h); }},
            {"NiSourceCubeMap", [](Reader& r, NiHeader& h) { return std::make_shared<NiSourceCubeMap>(r, h); }},
            {"NiAlphaProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiAlphaProperty>(r, h); }},
            {"NiSpecularProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiSpecularProperty>(r, h); }},
            {"NiStencilProperty", [](Reader& r, NiHeader& h) { return std::make_shared<NiStencilProperty>(r, h); }},
            {"NiTextureTransformController", [](Reader& r, NiHeader& h) { return std::make_shared<NiTextureTransformController>(r, h); }},
            {"NiFloatInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiFloatInterpolator>(r, h); }},
            {"NiFloatData", [](Reader& r, NiHeader& h) { return std::make_shared<NiFloatData>(r, h); }},
            {"NiMorphWeightsController", [](Reader& r, NiHeader& h) { return std::make_shared<NiMorphWeightsController>(r, h); }},
            {"NiBillboardNode", [](Reader& r, NiHeader& h) { return std::make_shared<NiBillboardNode>(r, h); }},
            {"NiSortAdjustNode", [](Reader& r, NiHeader& h) { return std::make_shared<NiSortAdjustNode>(r, h); }},
            {"NiBooleanExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiBooleanExtraData>(r, h); }},
            {"NiIntegerExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiIntegerExtraData>(r, h); }},
            {"NiIntegersExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiIntegersExtraData>(r, h); }},
            {"NiTriShape", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriShape>(r, h); }},
            {"NiTriShapeData", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriShapeData>(r, h); }},
            {"NiPixelData", [](Reader& r, NiHeader& h) { return std::make_shared<NiPixelData>(r, h); }},
            {"NiPersistentSrcTextureRendererData", [](Reader& r, NiHeader& h) { return std::make_shared<NiPersistentSrcTextureRendererData>(r, h); }},
            {"NiBoolData", [](Reader& r, NiHeader& h) { return std::make_shared<NiBoolData>(r, h); }},
            {"NiFloatExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiFloatExtraData>(r, h); }},
            {"NiTransformData", [](Reader& r, NiHeader& h) { return std::make_shared<NiTransformData>(r, h); }},
            {"NiTransformController", [](Reader& r, NiHeader& h) { return std::make_shared<NiTransformController>(r, h); }},
            {"NiTransformInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiTransformInterpolator>(r, h); }},
            {"NiPosData", [](Reader& r, NiHeader& h) { return std::make_shared<NiPosData>(r, h); }},
            {"NiPathInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiPathInterpolator>(r, h); }},
            {"NiDirectionalLight", [](Reader& r, NiHeader& h) { return std::make_shared<NiDirectionalLight>(r, h); }},
            {"NiPointLight", [](Reader& r, NiHeader& h) { return std::make_shared<NiPointLight>(r, h); }},
            {"NiAmbientLight", [](Reader& r, NiHeader& h) { return std::make_shared<NiAmbientLight>(r, h); }},
            {"NiColorExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiColorExtraData>(r, h); }},
            {"NiTextureEffect", [](Reader& r, NiHeader& h) { return std::make_shared<NiTextureEffect>(r, h); }}
};

void NiFile::parseBlocks() {
    blockOffsets.clear();
    blockActualSizes.clear();
    blockOffsets.reserve(header.numBlocks);
    blockActualSizes.reserve(header.numBlocks);

    for (uint32_t i = 0; i < header.numBlocks; ++i) {
        std::string blockType = getReadableText(header.blockTypes[header.blockTypeIndex[i]]);
        uint32_t expectedSize = (!header.blockSize.empty() && i < header.blockSize.size()) ? header.blockSize[i] : 0;
        size_t startPos = reader.tell();
        blockOffsets.push_back(startPos);

        auto it = factories.find(blockType);
        if (it != factories.end()) {
            try {
                blocks.push_back(it->second(reader, header));
            }
            catch (const std::exception& e) {
                printf("FATAL: Block %u (%s) threw: %s (startPos=%zu, curPos=%zu, expSize=%u)\n",
                       i, blockType.c_str(), e.what(), startPos, reader.tell(), expectedSize);
                throw;
            }
            size_t bytesRead = reader.tell() - startPos;
            if (!header.blockSize.empty() && bytesRead != expectedSize) {
                printf("DESYNC [%u] %s: read %zu, exp %u\n",
                       i, blockType.c_str(), bytesRead, expectedSize);
                reader.seek(startPos + expectedSize);
                blockActualSizes.push_back(expectedSize);
            }
            else {
                blockActualSizes.push_back(bytesRead);
            }
        }
        else {
            // printf("Unknown block type at index %u: %s\n", i, blockType.c_str());
            if (!header.blockSize.empty()) {
                reader.read(expectedSize);
            }
            blockActualSizes.push_back(expectedSize);
            blocks.push_back(nullptr);
        }
    }
}

void NiFile::parseDataStreams() {
    for (auto& block : blocks) {
        if (!block) {
            continue;
        }

        if (const auto& niMesh = dynamic_pointer_cast<NiMesh>(block)) {
            for (const auto& dataStreamRef : niMesh->dataStreams) {
                auto dataStream = dataStreamRef.stream.getReference(*this);
                if (dataStream == nullptr) continue;
                if (!dataStream->semanticData.empty()) continue;

                size_t numComps = dataStream->componentFormats.size();
                std::vector<size_t> compOffsets(numComps, 0);
                std::vector<size_t> compSizes(numComps, 0);
                size_t vertexStride = 0;
                for (size_t i = 0; i < numComps; ++i) {
                    compOffsets[i] = vertexStride;
                    compSizes[i] = getComponentFormatSize(dataStream->componentFormats[i]);
                    vertexStride += compSizes[i];
                }

                for (size_t c = 0; c < dataStreamRef.componentSemantics.size(); ++c) {
                    const auto& semantic = dataStreamRef.componentSemantics[c];

                    size_t cOffset = (c < compOffsets.size()) ? compOffsets[c] : 0;
                    size_t cSize = (c < compSizes.size()) ? compSizes[c] : 0;
                    ComponentFormat cFormat = (c < dataStream->componentFormats.size())
                        ? dataStream->componentFormats[c]
                        : ComponentFormat::F_UNKNOWN;

                    size_t stride = (vertexStride > 0) ? vertexStride : cSize;
                    if (stride == 0) continue;

                    size_t numElements = dataStream->numBytes / stride;
                    if (numElements == 0) continue;

                    const uint8_t* rawData = dataStream->data.data();
                    size_t dataSize = dataStream->data.size();

                    if (semantic.name == "POSITION" || semantic.name == "POSITION_BP") {
                        auto streamObj = std::make_unique<DataStreamPosition>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (off + sizeof(Vector3) <= dataSize) {
                                Vector3 pos;
                                std::memcpy(&pos, rawData + off, sizeof(Vector3));
                                streamObj->values.push_back(pos);
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "MORPH_POSITION" && semantic.index == 0) {
                        auto streamObj = std::make_unique<DataStreamMorphPosition>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (off + sizeof(Vector3) <= dataSize) {
                                Vector3 pos;
                                std::memcpy(&pos, rawData + off, sizeof(Vector3));
                                streamObj->values.push_back(pos);
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "NORMAL" || semantic.name == "NORMAL_BP") {
                        auto streamObj = std::make_unique<DataStreamNormal>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (off + sizeof(Vector3) <= dataSize) {
                                Vector3 norm;
                                std::memcpy(&norm, rawData + off, sizeof(Vector3));
                                streamObj->values.push_back(norm);
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "TEXCOORD") {
                        auto streamObj = std::make_unique<DataStreamTexCoord>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (off + sizeof(TexCoord) <= dataSize) {
                                TexCoord uv;
                                std::memcpy(&uv, rawData + off, sizeof(TexCoord));
                                streamObj->values.push_back(uv);
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "COLOR") {
                        auto streamObj = std::make_unique<DataStreamColor>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        bool isBgra = (cFormat == ComponentFormat::F_NORMUINT8_4_BGRA);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (off + 4 <= dataSize) {
                                if (isBgra) {
                                    uint8_t b = rawData[off + 0];
                                    uint8_t g = rawData[off + 1];
                                    uint8_t r = rawData[off + 2];
                                    uint8_t a = rawData[off + 3];
                                    streamObj->values.push_back(ByteColor4(r, g, b, a));
                                }
                                else {
                                    ByteColor4 col;
                                    std::memcpy(&col, rawData + off, sizeof(ByteColor4));
                                    streamObj->values.push_back(col);
                                }
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "INDEX") {
                        auto streamObj = std::make_unique<DataStreamIndex>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (cFormat == ComponentFormat::F_UINT32_1) {
                                if (off + sizeof(uint32_t) <= dataSize) {
                                    uint32_t idx;
                                    std::memcpy(&idx, rawData + off, sizeof(uint32_t));
                                    streamObj->values.push_back(static_cast<uint16_t>(idx));
                                }
                            }
                            else {
                                if (off + sizeof(uint16_t) <= dataSize) {
                                    uint16_t idx;
                                    std::memcpy(&idx, rawData + off, sizeof(uint16_t));
                                    streamObj->values.push_back(idx);
                                }
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else {
                        // TOOD: implement rest
                        // Non-fatal: skip other semantics ('MORPHWEIGHTS', 'BONE_PALETTE', 'BLENDWEIGHT', 'BLENDINDICES')
                    }
                }
            }
        }
    }
}

NiFile::NiFile(const std::vector<uint8_t>& data) : reader(data), header(reader) {
    parseBlocks();
    parseDataStreams();
}

NiFile::NiFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("Failed to open file: " + filePath);

    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
        throw std::runtime_error("Failed to read file: " + filePath);

    reader = Reader(buffer);
    header = NiHeader(reader);

    parseBlocks();
    parseDataStreams();
}