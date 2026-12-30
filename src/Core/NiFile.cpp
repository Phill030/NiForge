#include "Blocks/Animation/NiBoolInterpolator.hpp"
#include "Blocks/Animation/NiBoolTimelineInterpolator.hpp"
#include "Blocks/Animation/NiFlipController.hpp"
#include "Blocks/Animation/NiAlphaController.hpp"
#include "Blocks/Animation/NiBSplineBasisData.hpp"
#include "Blocks/Animation/NiBSplineCompFloatEvaluator.hpp"
#include "Blocks/Animation/NiBSplineCompTransformEvaluator.hpp"
#include "Blocks/Animation/NiBSplineCompTransformInterpolator.hpp"
#include "Blocks/Animation/NiBSplineData.hpp"
#include "Blocks/Animation/NiConstFloatEvaluator.hpp"
#include "Blocks/Animation/NiControllerSequence.hpp"
#include "Blocks/Animation/NiSequenceData.hpp"
#include "Blocks/Animation/NiTransformEvaluator.hpp"
#include "Blocks/Animation/NiLightDimmerController.hpp"
#include "Blocks/Animation/NiVisController.hpp"
#include "Blocks/Animation/NiMaterialColorController.hpp"
#include "Blocks/Animation/NiMorphMeshModifier.hpp"
#include "Blocks/Animation/NiMultiTargetTransformController.hpp"
#include "Blocks/Animation/NiPoint3Interpolator.hpp"
#include "Blocks/Animation/NiLookAtInterpolator.hpp"
#include "Blocks/Animation/NiColorData.hpp"
#include "Blocks/Animation/Particles/NiMeshPSysData.hpp"
#include "Blocks/Animation/Particles/NiMeshParticleSystem.hpp"
#include "Blocks/Animation/Particles/NiPSBoundUpdater.hpp"
#include "Blocks/Animation/Particles/NiPSBoxEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSCylinderEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSDragForce.hpp"
#include "Blocks/Animation/Particles/NiPSEmitParticlesCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSEmitterLifeSpanCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSEmitterRadiusCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSEmitterSpeedCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSFacingQuadGenerator.hpp"
#include "Blocks/Animation/Particles/NiPSForceActiveCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSGravityForce.hpp"
#include "Blocks/Animation/Particles/NiPSMeshEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSMeshParticleSystem.hpp"
#include "Blocks/Animation/Particles/NiPSParticleSystem.hpp"
#include "Blocks/Animation/Particles/NiPSPlanarCollider.hpp"
#include "Blocks/Animation/Particles/NiPSResetOnLoopCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSSimulator.hpp"
#include "Blocks/Animation/Particles/NiPSSimulatorCollidersStep.hpp"
#include "Blocks/Animation/Particles/NiPSSimulatorFinalStep.hpp"
#include "Blocks/Animation/Particles/NiPSSimulatorForcesStep.hpp"
#include "Blocks/Animation/Particles/NiPSSimulatorGeneralStep.hpp"
#include "Blocks/Animation/Particles/NiPSSpawner.hpp"
#include "Blocks/Animation/Particles/NiPSSphereEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSysAgeDeathModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysBoundUpdateModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysBoxEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSysColorModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysData.hpp"
#include "Blocks/Animation/Particles/NiPSysEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSysEmitterCtlr.hpp"
#include "Blocks/Animation/Particles/NiPSysGravityModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysGrowFadeModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysMeshEmitter.hpp"
#include "Blocks/Animation/Particles/NiPSysMeshUpdateModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysPositionModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysRotationModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysSpawnModifier.hpp"
#include "Blocks/Animation/Particles/NiPSysUpdateCtlr.hpp"
#include "Blocks/Animation/Particles/NiParticleSystem.hpp"
#include "Blocks/Animation/NiFloatExtraDataController.hpp"
#include "Blocks/Animation/NiMorphWeightsController.hpp"
#include "Blocks/Animation/NiTextureTransformController.hpp"
#include "Blocks/Animation/NiTransformController.hpp"
#include "Blocks/Data/NiBooleanExtraData.hpp"
#include "Blocks/Data/NiColorExtraData.hpp"
#include "Blocks/Data/NiFloatData.hpp"
#include "Blocks/Data/NiIntegerExtraData.hpp"
#include "Blocks/Data/NiIntegersExtraData.hpp"
#include "Blocks/Data/NiPixelData.hpp"
#include "Blocks/Data/NiPersistentSrcTextureRendererData.hpp"
#include "Blocks/Data/NiStringExtraData.hpp"
#include "Blocks/Data/NiTextKeyExtraData.hpp"
#include "Blocks/Data/NiTriShapeData.hpp"
#include "Blocks/Data/NiTriStripsData.hpp"
#include "Blocks/Data/NiFloatExtraData.hpp"
#include "Blocks/Data/NiTransformData.hpp"
#include "Blocks/Data/NiPosData.hpp"
#include "Blocks/Data/NiBoolData.hpp"
#include "Blocks/DataStreamData/DataStreamBlendIndices.hpp"
#include "Blocks/DataStreamData/DataStreamBlendWeight.hpp"
#include "Blocks/DataStreamData/DataStreamBonePalette.hpp"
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
#include "Blocks/Animation/NiFloatInterpolator.hpp"
#include "Blocks/NiLight.hpp"
#include "Blocks/NiMesh.hpp"
#include "Blocks/Animation/NiSkinningMeshModifier.hpp"
#include "Blocks/NiNode.hpp"
#include "Blocks/NiObject.hpp"
#include "Blocks/NiPointLight.hpp"
#include "Blocks/NiSpotLight.hpp"
#include "Blocks/NiCamera.hpp"
#include "Blocks/NiSortAdjustNode.hpp"
#include "Blocks/NiSourceCubeMap.hpp"
#include "Blocks/NiSourceTexture.hpp"
#include "Blocks/NiTextureEffect.hpp"
#include "Blocks/NiTriShape.hpp"
#include "Blocks/NiTriStrips.hpp"
#include "Blocks/Animation/NiTransformInterpolator.hpp"
#include "Blocks/Animation/NiPathInterpolator.hpp"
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
            {"NiTextKeyExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiTextKeyExtraData>(r, h); }},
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
            {"NiFloatExtraDataController", [](Reader& r, NiHeader& h) { return std::make_shared<NiFloatExtraDataController>(r, h); }},
            {"NiSkinningMeshModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiSkinningMeshModifier>(r, h); }},
            {"NiBillboardNode", [](Reader& r, NiHeader& h) { return std::make_shared<NiBillboardNode>(r, h); }},
            {"NiSortAdjustNode", [](Reader& r, NiHeader& h) { return std::make_shared<NiSortAdjustNode>(r, h); }},
            {"NiBooleanExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiBooleanExtraData>(r, h); }},
            {"NiIntegerExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiIntegerExtraData>(r, h); }},
            {"NiIntegersExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiIntegersExtraData>(r, h); }},
            {"NiTriShape", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriShape>(r, h); }},
            {"NiTriShapeData", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriShapeData>(r, h); }},
            {"NiTriStrips", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriStrips>(r, h); }},
            {"NiTriStripsData", [](Reader& r, NiHeader& h) { return std::make_shared<NiTriStripsData>(r, h); }},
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
            {"NiSpotLight", [](Reader& r, NiHeader& h) { return std::make_shared<NiSpotLight>(r, h); }},
            {"NiCamera", [](Reader& r, NiHeader& h) { return std::make_shared<NiCamera>(r, h); }},
            {"NiAmbientLight", [](Reader& r, NiHeader& h) { return std::make_shared<NiAmbientLight>(r, h); }},
            {"NiColorExtraData", [](Reader& r, NiHeader& h) { return std::make_shared<NiColorExtraData>(r, h); }},
            {"NiTextureEffect", [](Reader& r, NiHeader& h) { return std::make_shared<NiTextureEffect>(r, h); }},
            {"NiBoolInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiBoolInterpolator>(r, h); }},
            {"NiBoolTimelineInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiBoolTimelineInterpolator>(r, h); }},
            {"NiFlipController", [](Reader& r, NiHeader& h) { return std::make_shared<NiFlipController>(r, h); }},
            {"NiAlphaController", [](Reader& r, NiHeader& h) { return std::make_shared<NiAlphaController>(r, h); }},
            {"NiBSplineBasisData", [](Reader& r, NiHeader& h) { return std::make_shared<NiBSplineBasisData>(r, h); }},
            {"NiBSplineCompFloatEvaluator", [](Reader& r, NiHeader& h) { return std::make_shared<NiBSplineCompFloatEvaluator>(r, h); }},
            {"NiBSplineCompTransformEvaluator", [](Reader& r, NiHeader& h) { return std::make_shared<NiBSplineCompTransformEvaluator>(r, h); }},
            {"NiBSplineCompTransformInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiBSplineCompTransformInterpolator>(r, h); }},
            {"NiBSplineData", [](Reader& r, NiHeader& h) { return std::make_shared<NiBSplineData>(r, h); }},
            {"NiConstFloatEvaluator", [](Reader& r, NiHeader& h) { return std::make_shared<NiConstFloatEvaluator>(r, h); }},
            {"NiControllerSequence", [](Reader& r, NiHeader& h) { return std::make_shared<NiControllerSequence>(r, h); }},
            {"NiSequenceData", [](Reader& r, NiHeader& h) { return std::make_shared<NiSequenceData>(r, h); }},
            {"NiTransformEvaluator", [](Reader& r, NiHeader& h) { return std::make_shared<NiTransformEvaluator>(r, h); }},
            {"NiLightDimmerController", [](Reader& r, NiHeader& h) { return std::make_shared<NiLightDimmerController>(r, h); }},
            {"NiVisController", [](Reader& r, NiHeader& h) { return std::make_shared<NiVisController>(r, h); }},
            {"NiMaterialColorController", [](Reader& r, NiHeader& h) { return std::make_shared<NiMaterialColorController>(r, h); }},
            {"NiMorphMeshModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiMorphMeshModifier>(r, h); }},
            {"NiPSBoundUpdater", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSBoundUpdater>(r, h); }},
            {"NiPSBoxEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSBoxEmitter>(r, h); }},
            {"NiPSCylinderEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSCylinderEmitter>(r, h); }},
            {"NiPSSphereEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSphereEmitter>(r, h); }},
            {"NiPSDragForce", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSDragForce>(r, h); }},
            {"NiPSEmitParticlesCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSEmitParticlesCtlr>(r, h); }},
            {"NiPSEmitterRadiusCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSEmitterRadiusCtlr>(r, h); }},
            {"NiPSEmitterSpeedCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSEmitterSpeedCtlr>(r, h); }},
            {"NiPSEmitterLifeSpanCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSEmitterLifeSpanCtlr>(r, h); }},
            {"NiPSFacingQuadGenerator", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSFacingQuadGenerator>(r, h); }},
            {"NiPSForceActiveCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSForceActiveCtlr>(r, h); }},
            {"NiPSGravityForce", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSGravityForce>(r, h); }},
            {"NiPSMeshEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSMeshEmitter>(r, h); }},
            {"NiPSMeshParticleSystem", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSMeshParticleSystem>(r, h); }},
            {"NiPSParticleSystem", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSParticleSystem>(r, h); }},
            {"NiPSPlanarCollider", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSPlanarCollider>(r, h); }},
            {"NiPSSimulator", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSimulator>(r, h); }},
            {"NiPSSimulatorCollidersStep", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSimulatorCollidersStep>(r, h); }},
            {"NiPSSimulatorFinalStep", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSimulatorFinalStep>(r, h); }},
            {"NiPSSimulatorForcesStep", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSimulatorForcesStep>(r, h); }},
            {"NiPSSimulatorGeneralStep", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSimulatorGeneralStep>(r, h); }},
            {"NiPSSpawner", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSSpawner>(r, h); }},
            {"NiPoint3Interpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiPoint3Interpolator>(r, h); }},
            {"NiLookAtInterpolator", [](Reader& r, NiHeader& h) { return std::make_shared<NiLookAtInterpolator>(r, h); }},
            {"NiPSResetOnLoopCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSResetOnLoopCtlr>(r, h); }},
            {"NiColorData", [](Reader& r, NiHeader& h) { return std::make_shared<NiColorData>(r, h); }},
            {"NiMultiTargetTransformController", [](Reader& r, NiHeader& h) { return std::make_shared<NiMultiTargetTransformController>(r, h); }},
            {"NiMeshPSysData", [](Reader& r, NiHeader& h) { return std::make_shared<NiMeshPSysData>(r, h); }},
            {"NiMeshParticleSystem", [](Reader& r, NiHeader& h) { return std::make_shared<NiMeshParticleSystem>(r, h); }},
            {"NiPSysAgeDeathModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysAgeDeathModifier>(r, h); }},
            {"NiPSysBoundUpdateModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysBoundUpdateModifier>(r, h); }},
            {"NiPSysBoxEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysBoxEmitter>(r, h); }},
            {"NiPSysColorModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysColorModifier>(r, h); }},
            {"NiPSysData", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysData>(r, h); }},
            {"NiPSysEmitterCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysEmitterCtlr>(r, h); }},
            {"NiPSysGravityModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysGravityModifier>(r, h); }},
            {"NiPSysGrowFadeModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysGrowFadeModifier>(r, h); }},
            {"NiPSysMeshEmitter", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysMeshEmitter>(r, h); }},
            {"NiPSysMeshUpdateModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysMeshUpdateModifier>(r, h); }},
            {"NiPSysPositionModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysPositionModifier>(r, h); }},
            {"NiPSysRotationModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysRotationModifier>(r, h); }},
            {"NiPSysSpawnModifier", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysSpawnModifier>(r, h); }},
            {"NiPSysUpdateCtlr", [](Reader& r, NiHeader& h) { return std::make_shared<NiPSysUpdateCtlr>(r, h); }},
            {"NiParticleSystem", [](Reader& r, NiHeader& h) { return std::make_shared<NiParticleSystem>(r, h); }}
};

void NiFile::parseBlocks() {
    blockOffsets.clear();
    blockActualSizes.clear();
    blockOffsets.reserve(header.numBlocks);
    blockActualSizes.reserve(header.numBlocks);

    for (uint32_t i = 0; i < header.numBlocks; ++i) {
        if (i >= header.blockTypeIndex.size()) {
            blocks.push_back(nullptr);
            blockActualSizes.push_back(0);
            continue;
        }
        uint16_t typeIdx = header.blockTypeIndex[i];
        std::string blockType = (typeIdx < header.blockTypes.size()) ? getReadableText(header.blockTypes[typeIdx]) : "";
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
                    else if (semantic.name == "BLENDWEIGHT") {
                        auto streamObj = std::make_unique<DataStreamBlendWeight>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            std::array<float, 4> w{ 0.0f, 0.0f, 0.0f, 0.0f };
                            if (cFormat == ComponentFormat::F_FLOAT32_4 && off + 16 <= dataSize) {
                                std::memcpy(w.data(), rawData + off, 16);
                            }
                            else if (cFormat == ComponentFormat::F_FLOAT32_3 && off + 12 <= dataSize) {
                                std::memcpy(w.data(), rawData + off, 12);
                                float rem = 1.0f - (w[0] + w[1] + w[2]);
                                w[3] = (rem > 0.0f) ? rem : 0.0f;
                            }
                            else if ((cFormat == ComponentFormat::F_NORMUINT8_4 || cFormat == ComponentFormat::F_UINT8_4) && off + 4 <= dataSize) {
                                for (int k = 0; k < 4; ++k) w[k] = rawData[off + k] / 255.0f;
                            }
                            else if (cFormat == ComponentFormat::F_FLOAT32_2 && off + 8 <= dataSize) {
                                std::memcpy(w.data(), rawData + off, 8);
                                float rem = 1.0f - (w[0] + w[1]);
                                w[2] = (rem > 0.0f) ? rem : 0.0f;
                            }
                            else if (cFormat == ComponentFormat::F_FLOAT32_1 && off + 4 <= dataSize) {
                                std::memcpy(w.data(), rawData + off, 4);
                            }
                            streamObj->values.push_back(w);
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "BLENDINDICES") {
                        auto streamObj = std::make_unique<DataStreamBlendIndices>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            std::array<uint16_t, 4> bi{ 0, 0, 0, 0 };
                            if ((cFormat == ComponentFormat::F_UINT8_4 || cFormat == ComponentFormat::F_NORMUINT8_4 || cFormat == ComponentFormat::F_INT8_4) && off + 4 <= dataSize) {
                                for (int k = 0; k < 4; ++k) bi[k] = rawData[off + k];
                            }
                            else if ((cFormat == ComponentFormat::F_UINT16_4 || cFormat == ComponentFormat::F_INT16_4) && off + 8 <= dataSize) {
                                std::memcpy(bi.data(), rawData + off, 8);
                            }
                            streamObj->values.push_back(bi);
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else if (semantic.name == "BONE_PALETTE") {
                        auto streamObj = std::make_unique<DataStreamBonePalette>();
                        streamObj->index = semantic.index;
                        streamObj->values.reserve(numElements);
                        for (size_t v = 0; v < numElements; ++v) {
                            size_t off = v * stride + cOffset;
                            if (cFormat == ComponentFormat::F_UINT32_1 && off + 4 <= dataSize) {
                                uint32_t idx = 0;
                                std::memcpy(&idx, rawData + off, 4);
                                streamObj->values.push_back(static_cast<uint16_t>(idx));
                            }
                            else if (off + 2 <= dataSize) {
                                uint16_t idx = 0;
                                std::memcpy(&idx, rawData + off, 2);
                                streamObj->values.push_back(idx);
                            }
                        }
                        dataStream->semanticData.push_back(std::move(streamObj));
                    }
                    else {
                        // Non-fatal: skip other semantics ('MORPHWEIGHTS', etc.)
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