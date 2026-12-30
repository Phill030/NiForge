cmake_minimum_required (VERSION 3.20)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("NiForge")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

set(HEADER_FILES
    "src/Defines.hpp"
    "src/Reader.hpp"
    "src/Core/NiVersion.hpp"
    "src/Core/NiHeader.hpp"
    "src/Core/NiFile.hpp"

    "src/Types/Color3.hpp"
    "src/Types/Color4.hpp"
    "src/Types/MatchGroup.hpp"
    "src/Types/MaterialData.hpp"
    "src/Types/Matrix.hpp"
    "src/Types/MipMap.hpp"
    "src/Types/Ref.hpp"
    "src/Types/ShaderTexDesc.hpp"
    "src/Types/TexCoord.hpp"
    "src/Types/TexDesc.hpp"
    "src/Types/Triangle.hpp"
    "src/Types/Vector3.hpp"
    "src/Types/Key.hpp"
    "src/Types/KeyGroup.hpp"

    "src/Blocks/AbstractAdditionalGeometryData.hpp"
    "src/Blocks/NiAvObject.hpp"
    "src/Blocks/NiBillboardNode.hpp"
    "src/Blocks/NiBound.hpp"
    "src/Blocks/NiDataStream.hpp"
    "src/Blocks/NiDynamicEffect.hpp"
    "src/Blocks/NiLight.hpp"
    "src/Blocks/NiAmbientLight.hpp"
    "src/Blocks/NiDirectionalLight.hpp"
    "src/Blocks/NiPointLight.hpp"
    "src/Blocks/NiSpotLight.hpp"
    "src/Blocks/NiCamera.hpp"
    "src/Blocks/NiTextureEffect.hpp"
    "src/Blocks/Animation/NiFloatInterpolator.hpp"
    "src/Blocks/NiGeometry.hpp"
    "src/Blocks/Animation/NiInterpolator.hpp"
    "src/Blocks/Animation/NiKeyBasedInterpolator.hpp"
    "src/Blocks/NiMesh.hpp"
    "src/Blocks/NiMeshModifier.hpp"
    "src/Blocks/Animation/NiSkinningMeshModifier.hpp"
    "src/Blocks/Animation/NiBoolInterpolator.hpp"
    "src/Blocks/Animation/NiBoolTimelineInterpolator.hpp"
    "src/Blocks/Animation/NiFlipController.hpp"
    "src/Blocks/Animation/NiMaterialColorController.hpp"
    "src/Blocks/Animation/NiMorphMeshModifier.hpp"
    "src/Blocks/Animation/NiMultiTargetTransformController.hpp"
    "src/Blocks/Animation/NiPoint3Interpolator.hpp"
    "src/Blocks/Animation/NiLookAtInterpolator.hpp"
    "src/Blocks/Animation/NiColorData.hpp"
    "src/Blocks/Animation/Particles/NiMeshPSysData.hpp"
    "src/Blocks/Animation/Particles/NiMeshParticleSystem.hpp"
    "src/Blocks/Animation/Particles/NiPSBoundUpdater.hpp"
    "src/Blocks/Animation/Particles/NiPSBoxEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSCylinderEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSDragForce.hpp"
    "src/Blocks/Animation/Particles/NiPSEmitParticlesCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSEmitterLifeSpanCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSEmitterRadiusCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSEmitterSpeedCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSFacingQuadGenerator.hpp"
    "src/Blocks/Animation/Particles/NiPSForceActiveCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSGravityForce.hpp"
    "src/Blocks/Animation/Particles/NiPSMeshEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSMeshParticleSystem.hpp"
    "src/Blocks/Animation/Particles/NiPSParticleSystem.hpp"
    "src/Blocks/Animation/Particles/NiPSPlanarCollider.hpp"
    "src/Blocks/Animation/Particles/NiPSResetOnLoopCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSSimulator.hpp"
    "src/Blocks/Animation/Particles/NiPSSimulatorCollidersStep.hpp"
    "src/Blocks/Animation/Particles/NiPSSimulatorFinalStep.hpp"
    "src/Blocks/Animation/Particles/NiPSSimulatorForcesStep.hpp"
    "src/Blocks/Animation/Particles/NiPSSimulatorGeneralStep.hpp"
    "src/Blocks/Animation/Particles/NiPSSpawner.hpp"
    "src/Blocks/Animation/Particles/NiPSSphereEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSysAgeDeathModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysBoundUpdateModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysBoxEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSysColorModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysData.hpp"
    "src/Blocks/Animation/Particles/NiPSysEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSysEmitterCtlr.hpp"
    "src/Blocks/Animation/Particles/NiPSysGravityModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysGrowFadeModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysMeshEmitter.hpp"
    "src/Blocks/Animation/Particles/NiPSysMeshUpdateModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysPositionModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysRotationModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysSpawnModifier.hpp"
    "src/Blocks/Animation/Particles/NiPSysUpdateCtlr.hpp"
    "src/Blocks/Animation/Particles/NiParticleSystem.hpp"
    "src/Blocks/NiNode.hpp"
    "src/Blocks/NiObject.hpp"
    "src/Blocks/NiObjectNet.hpp"
    "src/Blocks/NiPalette.hpp"
    "src/Blocks/NiPixelFormat.hpp"
    "src/Blocks/Animation/NiSkinInstance.hpp"
    "src/Blocks/NiSourceTexture.hpp"
    "src/Blocks/NiSourceCubeMap.hpp"
    "src/Blocks/NiTexture.hpp"
    "src/Blocks/NiTriBasedGeom.hpp"
    "src/Blocks/NiTriShape.hpp"
    "src/Blocks/NiTriStrips.hpp"
    "src/Blocks/NiSortAdjustNode.hpp"


    "src/Blocks/Animation/NiAlphaController.hpp"
    "src/Blocks/Animation/NiBSplineBasisData.hpp"
    "src/Blocks/Animation/NiBSplineCompFloatEvaluator.hpp"
    "src/Blocks/Animation/NiBSplineCompTransformEvaluator.hpp"
    "src/Blocks/Animation/NiBSplineCompTransformInterpolator.hpp"
    "src/Blocks/Animation/NiBSplineData.hpp"
    "src/Blocks/Animation/NiConstFloatEvaluator.hpp"
    "src/Blocks/Animation/NiControllerSequence.hpp"
    "src/Blocks/Animation/NiEvaluator.hpp"
    "src/Blocks/Animation/NiSequenceData.hpp"
    "src/Blocks/Animation/NiTransformEvaluator.hpp"
    "src/Blocks/Animation/NiFloatInterpController.hpp"
    "src/Blocks/Animation/NiLightDimmerController.hpp"
    "src/Blocks/Animation/NiExtraDataController.hpp"
    "src/Blocks/Animation/NiFloatExtraDataController.hpp"
    "src/Blocks/Animation/NiInterpController.hpp"
    "src/Blocks/Animation/NiMorphWeightsController.hpp"
    "src/Blocks/Animation/NiSingleInterpController.hpp"
    "src/Blocks/Animation/NiTextureTransformController.hpp"
    "src/Blocks/Animation/NiTimeController.hpp"
    "src/Blocks/Animation/NiKeyframeController.hpp"
    "src/Blocks/Animation/NiTransformController.hpp"
    "src/Blocks/Animation/NiVisController.hpp"
    "src/Blocks/Animation/NiPathInterpolator.hpp"
    "src/Blocks/Animation/NiTransformInterpolator.hpp"

    "src/Blocks/Data/NiBoolData.hpp"
    "src/Blocks/Data/NiBooleanExtraData.hpp"
    "src/Blocks/Data/NiColorExtraData.hpp"
    "src/Blocks/Data/NiExtraData.hpp"
    "src/Blocks/Data/NiFloatData.hpp"
    "src/Blocks/Data/NiGeometryData.hpp"
    "src/Blocks/Data/NiIntegerExtraData.hpp"
    "src/Blocks/Data/NiIntegersExtraData.hpp"
    "src/Blocks/Data/NiPixelData.hpp"
    "src/Blocks/Data/NiPersistentSrcTextureRendererData.hpp"
    "src/Blocks/Data/NiStringExtraData.hpp"
    "src/Blocks/Data/NiTextKeyExtraData.hpp"
    "src/Blocks/Data/NiTriShapeData.hpp"
    "src/Blocks/Data/NiTriStripsData.hpp"
    "src/Blocks/Data/NiTriBasedGeomData.hpp"

    "src/Blocks/DataStreamData/DataStreamBlendIndices.hpp"
    "src/Blocks/DataStreamData/DataStreamBlendWeight.hpp"
    "src/Blocks/DataStreamData/DataStreamBonePalette.hpp"
    "src/Blocks/DataStreamData/DataStreamColor.hpp"
    "src/Blocks/DataStreamData/DataStreamData.hpp"
    "src/Blocks/DataStreamData/DataStreamIndex.hpp"
    "src/Blocks/DataStreamData/DataStreamNormal.hpp"
    "src/Blocks/DataStreamData/DataStreamPosition.hpp"
    "src/Blocks/DataStreamData/DataStreamTexCoord.hpp"
    "src/Blocks/DataStreamData/DataStreamMorphPosition.hpp"

    "src/Blocks/Property/NiAlphaProperty.hpp"
    "src/Blocks/Property/NiMaterialProperty.hpp"
    "src/Blocks/Property/NiProperty.hpp"
    "src/Blocks/Property/NiSpecularProperty.hpp"
    "src/Blocks/Property/NiStencilProperty.hpp"
    "src/Blocks/Property/NiTexturingProperty.hpp"
    "src/Blocks/Property/NiVertexColorProperty.hpp"
    "src/Blocks/Property/NiZBufferProperty.hpp"
)

set(SOURCE_FILES
    "src/Reader.cpp"
    "src/Core/NiFile.cpp"
)

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# TESTS
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
add_executable(NiForgeTests
    tests/test_parser.cpp
)
# END TESTS

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20)
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE NIFORGE_EXPORTS)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

# TESTS

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/data")
    add_custom_command(TARGET NiForgeTests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/data"
        $<TARGET_FILE_DIR:NiForgeTests>/data
        COMMENT "Copying test data for NiForgeTests..."
    )
endif()

target_link_libraries(NiForgeTests PRIVATE NiForge gtest_main)
include(GoogleTest)
gtest_discover_tests(NiForgeTests)
target_include_directories(NiForgeTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

#END TESTS