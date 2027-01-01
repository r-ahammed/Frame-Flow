cmake_minimum_required(VERSION 3.20)

project(FRAMEFLOW
    VERSION 0.1.0
    DESCRIPTION "FRAMEFLOW native procedural video-generation engine and editor"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Debug for single-config generators (e.g., Ninja) when unspecified
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build (Debug Release RelWithDebInfo MinSizeRel)." FORCE)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(OpenAL CONFIG REQUIRED)

# Shared compiler options and include root for all FRAMEFLOW C++ modules
add_library(FrameFlowBuildOptions INTERFACE)
target_include_directories(FrameFlowBuildOptions
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
if(MSVC)
    target_compile_options(FrameFlowBuildOptions INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W4>)
else()
    target_compile_options(FrameFlowBuildOptions INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>)
endif()

# Core module (logging, math, undo/redo, configuration, foundational utilities)
add_library(FrameFlowCore STATIC
    src/Core/Logger.cpp
    src/Core/Math.cpp
    src/Core/CommandHistory.cpp
    src/Core/AutosaveManager.cpp
    src/Core/DependencyGraph.cpp
)
target_link_libraries(FrameFlowCore
    PUBLIC
        FrameFlowBuildOptions
        glm::glm
)

# Platform module (GLFW windowing, input, OpenGL context creation)
add_library(FrameFlowPlatform STATIC
    src/Platform/Window.cpp
)
target_include_directories(FrameFlowPlatform
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)
target_compile_definitions(FrameFlowPlatform
    PRIVATE
        GLFW_INCLUDE_NONE
)
target_link_libraries(FrameFlowPlatform
    PUBLIC
        FrameFlowCore
    PRIVATE
        glfw
)

# Renderer module (GLAD loader, shaders, meshes, textures, materials, FBO, OpenGL rendering)
add_library(FrameFlowRenderer STATIC
    src/Renderer/Shader.cpp
    src/Renderer/Mesh.cpp
    src/Renderer/SkinnedMesh.cpp
    src/Renderer/Texture2D.cpp
    src/Renderer/Material.cpp
    src/Renderer/Framebuffer.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/ParticleSystem.cpp
    src/Renderer/WeatherSystem.cpp
    src/Renderer/InstancedBatch.cpp
    external/glad/src/gl.c
)
target_include_directories(FrameFlowRenderer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
        ${CMAKE_CURRENT_SOURCE_DIR}/external/stb
)
target_link_libraries(FrameFlowRenderer
    PUBLIC
        FrameFlowCore
    PRIVATE
        FrameFlowBuildOptions
)
if(WIN32)
    target_link_libraries(FrameFlowRenderer PRIVATE opengl32)
endif()

# Scene module (cameras, camera controls, scene graph, transforms, lights, serialization)
add_library(FrameFlowScene STATIC
    src/Scene/Camera.cpp
    src/Scene/CameraController.cpp
    src/Scene/CinematicCameraRig.cpp
    src/Scene/TransformComponent.cpp
    src/Scene/TransformGizmo.cpp
    src/Scene/Scene.cpp
    src/Scene/SceneSerializer.cpp
)
target_link_libraries(FrameFlowScene
    PUBLIC
        FrameFlowCore
    PRIVATE
        nlohmann_json::nlohmann_json
)

# Animation module (keyframes, interpolation, tracks, clips, controller, skeletons)
add_library(FrameFlowAnimation STATIC
    src/Animation/Animation.cpp
    src/Animation/AnimationController.cpp
    src/Animation/Skeleton.cpp
    src/Animation/FacialExpression.cpp
    src/Animation/CharacterInteraction.cpp
    src/Animation/CharacterLocomotion.cpp
    src/Animation/PoseLibrary.cpp
    src/Animation/CharacterEntity.cpp
)
target_link_libraries(FrameFlowAnimation
    PUBLIC
        FrameFlowCore
        FrameFlowScene
)

# Video & Timeline module (multi-track timeline, clips, trimming, transitions, FFmpeg MP4 export)
add_library(FrameFlowVideo STATIC
    src/Video/Timeline.cpp
    src/Video/VideoExporter.cpp
    src/Video/RenderQueue.cpp
    src/Video/FrameCache.cpp
)
target_link_libraries(FrameFlowVideo
    PUBLIC
        FrameFlowCore
)

# Procedural generation module (seeded PRNG, Perlin/FBM noise, voxel chunk mesher, terrain)
add_library(FrameFlowProcedural STATIC
    src/Procedural/Noise.cpp
    src/Procedural/VoxelChunk.cpp
    src/Procedural/VoxelChunkManager.cpp
    src/Procedural/BlockCharacter.cpp
    src/Procedural/CartoonCharacter.cpp
    src/Procedural/WorldGenerator.cpp
    src/Procedural/DestructionEffects.cpp
    src/Procedural/NodeGraph.cpp
)
target_link_libraries(FrameFlowProcedural
    PUBLIC
        FrameFlowCore
        FrameFlowRenderer
        FrameFlowAnimation
        FrameFlowVideo
)

# Assets module (Assimp 3D model importing)
add_library(FrameFlowAssets STATIC
    src/Assets/ModelImporter.cpp
    src/Assets/AssetCache.cpp
)
target_link_libraries(FrameFlowAssets
    PUBLIC
        FrameFlowCore
        FrameFlowRenderer
    PRIVATE
        assimp::assimp
)

# Audio module (OpenAL Soft RAII engine, WAV/PCM buffers, sources)
add_library(FrameFlowAudio STATIC
    src/Audio/AudioEngine.cpp
    src/Audio/AudioMixer.cpp
    src/Audio/AudioCueLibrary.cpp
    src/Audio/AudioEnvelope.cpp
)
target_link_libraries(FrameFlowAudio
    PUBLIC
        FrameFlowCore
    PRIVATE
        OpenAL::OpenAL
)

# AI Story & Text-to-Scene module
add_library(FrameFlowAI STATIC
    src/AI/StoryGenerator.cpp
)
target_link_libraries(FrameFlowAI
    PUBLIC
        FrameFlowCore
        FrameFlowRenderer
        FrameFlowScene
        FrameFlowAnimation
        FrameFlowVideo
        FrameFlowProcedural
    PRIVATE
        nlohmann_json::nlohmann_json
)

# Editor module (Dear ImGui Docking, viewport panel, hierarchy, inspector, asset browser)
add_library(FrameFlowEditor STATIC
    src/Editor/EditorUI.cpp
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(FrameFlowEditor
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends
)
target_link_libraries(FrameFlowEditor
    PUBLIC
        FrameFlowCore
        FrameFlowScene
        FrameFlowAnimation
        FrameFlowVideo
        FrameFlowProcedural
        FrameFlowAI
    PRIVATE
        glfw
)

# Main executable (Application coordinator + entry point)
add_executable(FRAMEFLOW
    src/main.cpp
    src/Core/Application.cpp
)
target_link_libraries(FRAMEFLOW
    PRIVATE
        FrameFlowCore
        FrameFlowPlatform
        FrameFlowRenderer
        FrameFlowScene
        FrameFlowAnimation
        FrameFlowVideo
        FrameFlowAudio
        FrameFlowEditor
)

set_target_properties(FRAMEFLOW PROPERTIES
    OUTPUT_NAME "FRAMEFLOW"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

enable_testing()

add_executable(FrameFlowVectorMathTests
    tests/VectorMathTests.cpp
)
target_link_libraries(FrameFlowVectorMathTests
    PRIVATE
        FrameFlowCore
)
set_target_properties(FrameFlowVectorMathTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME VectorMathTests COMMAND FrameFlowVectorMathTests)

add_executable(FrameFlowMatrixMathTests
    tests/MatrixMathTests.cpp
)
target_link_libraries(FrameFlowMatrixMathTests
    PRIVATE
        FrameFlowCore
)
set_target_properties(FrameFlowMatrixMathTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME MatrixMathTests COMMAND FrameFlowMatrixMathTests)

add_executable(FrameFlowCameraTests
    tests/CameraTests.cpp
)
target_link_libraries(FrameFlowCameraTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowCameraTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME CameraTests COMMAND FrameFlowCameraTests)

add_executable(FrameFlowCameraControllerTests
    tests/CameraControllerTests.cpp
)
target_link_libraries(FrameFlowCameraControllerTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowCameraControllerTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME CameraControllerTests COMMAND FrameFlowCameraControllerTests)

add_executable(FrameFlowSceneTests
    tests/SceneTests.cpp
)
target_link_libraries(FrameFlowSceneTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowSceneTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME SceneTests COMMAND FrameFlowSceneTests)

add_executable(FrameFlowScenePickingTests
    tests/ScenePickingTests.cpp
)
target_link_libraries(FrameFlowScenePickingTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowScenePickingTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME ScenePickingTests COMMAND FrameFlowScenePickingTests)

add_executable(FrameFlowSceneSerializationTests
    tests/SceneSerializationTests.cpp
)
target_link_libraries(FrameFlowSceneSerializationTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowSceneSerializationTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME SceneSerializationTests COMMAND FrameFlowSceneSerializationTests)

add_executable(FrameFlowAnimationTests
    tests/AnimationTests.cpp
)
target_link_libraries(FrameFlowAnimationTests
    PRIVATE
        FrameFlowAnimation
)
set_target_properties(FrameFlowAnimationTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME AnimationTests COMMAND FrameFlowAnimationTests)

add_executable(FrameFlowTimelineAndUndoTests
    tests/TimelineAndUndoTests.cpp
)
target_link_libraries(FrameFlowTimelineAndUndoTests
    PRIVATE
        FrameFlowVideo
)
set_target_properties(FrameFlowTimelineAndUndoTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME TimelineAndUndoTests COMMAND FrameFlowTimelineAndUndoTests)

add_executable(FrameFlowVideoExportTests
    tests/VideoExportTests.cpp
)
target_link_libraries(FrameFlowVideoExportTests
    PRIVATE
        FrameFlowVideo
)
set_target_properties(FrameFlowVideoExportTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME VideoExportTests COMMAND FrameFlowVideoExportTests)

add_executable(FrameFlowProceduralTests
    tests/ProceduralTests.cpp
)
target_link_libraries(FrameFlowProceduralTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowProceduralTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME ProceduralTests COMMAND FrameFlowProceduralTests)

add_executable(FrameFlowModelImporterTests
    tests/ModelImporterTests.cpp
)
target_link_libraries(FrameFlowModelImporterTests
    PRIVATE
        FrameFlowAssets
)
set_target_properties(FrameFlowModelImporterTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME ModelImporterTests COMMAND FrameFlowModelImporterTests)

add_executable(FrameFlowAudioTests
    tests/AudioTests.cpp
)
target_link_libraries(FrameFlowAudioTests
    PRIVATE
        FrameFlowAudio
)
set_target_properties(FrameFlowAudioTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME AudioTests COMMAND FrameFlowAudioTests)

add_executable(FrameFlowSkeletonTests
    tests/SkeletonTests.cpp
)
target_link_libraries(FrameFlowSkeletonTests
    PRIVATE
        FrameFlowAnimation
)
set_target_properties(FrameFlowSkeletonTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME SkeletonTests COMMAND FrameFlowSkeletonTests)

add_executable(FrameFlowStoryGeneratorTests
    tests/StoryGeneratorTests.cpp
)
target_link_libraries(FrameFlowStoryGeneratorTests
    PRIVATE
        FrameFlowAI
)
set_target_properties(FrameFlowStoryGeneratorTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME StoryGeneratorTests COMMAND FrameFlowStoryGeneratorTests)

add_executable(FrameFlowRiggingAndFrustumTests
    tests/RiggingAndFrustumTests.cpp
)
target_link_libraries(FrameFlowRiggingAndFrustumTests
    PRIVATE
        FrameFlowAnimation
        FrameFlowRenderer
)
set_target_properties(FrameFlowRiggingAndFrustumTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME RiggingAndFrustumTests COMMAND FrameFlowRiggingAndFrustumTests)

add_executable(FrameFlowAutosaveAndParticleTests
    tests/AutosaveAndParticleTests.cpp
)
target_link_libraries(FrameFlowAutosaveAndParticleTests
    PRIVATE
        FrameFlowCore
        FrameFlowRenderer
)
set_target_properties(FrameFlowAutosaveAndParticleTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME AutosaveAndParticleTests COMMAND FrameFlowAutosaveAndParticleTests)

add_executable(FrameFlowRenderQueueAndCacheTests
    tests/RenderQueueAndCacheTests.cpp
)
target_link_libraries(FrameFlowRenderQueueAndCacheTests
    PRIVATE
        FrameFlowVideo
)
set_target_properties(FrameFlowRenderQueueAndCacheTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME RenderQueueAndCacheTests COMMAND FrameFlowRenderQueueAndCacheTests)

add_executable(FrameFlowBlockCharacterTests
    tests/BlockCharacterTests.cpp
)
target_link_libraries(FrameFlowBlockCharacterTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowBlockCharacterTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME BlockCharacterTests COMMAND FrameFlowBlockCharacterTests)

add_executable(FrameFlowWorldGeneratorTests
    tests/WorldGeneratorTests.cpp
)
target_link_libraries(FrameFlowWorldGeneratorTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowWorldGeneratorTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME WorldGeneratorTests COMMAND FrameFlowWorldGeneratorTests)

add_executable(FrameFlowWeatherSystemTests
    tests/WeatherSystemTests.cpp
)
target_link_libraries(FrameFlowWeatherSystemTests
    PRIVATE
        FrameFlowRenderer
)
set_target_properties(FrameFlowWeatherSystemTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME WeatherSystemTests COMMAND FrameFlowWeatherSystemTests)

add_executable(FrameFlowAssetCacheTests
    tests/AssetCacheTests.cpp
)
target_link_libraries(FrameFlowAssetCacheTests
    PRIVATE
        FrameFlowAssets
)
set_target_properties(FrameFlowAssetCacheTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME AssetCacheTests COMMAND FrameFlowAssetCacheTests)

add_executable(FrameFlowFacialExpressionTests
    tests/FacialExpressionTests.cpp
)
target_link_libraries(FrameFlowFacialExpressionTests
    PRIVATE
        FrameFlowAnimation
)
set_target_properties(FrameFlowFacialExpressionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME FacialExpressionTests COMMAND FrameFlowFacialExpressionTests)

add_executable(FrameFlowCinematicCameraTests
    tests/CinematicCameraTests.cpp
)
target_link_libraries(FrameFlowCinematicCameraTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowCinematicCameraTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME CinematicCameraTests COMMAND FrameFlowCinematicCameraTests)

add_executable(FrameFlowDestructionTests
    tests/DestructionTests.cpp
)
target_link_libraries(FrameFlowDestructionTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowDestructionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME DestructionTests COMMAND FrameFlowDestructionTests)

add_executable(FrameFlowCharacterInteractionTests
    tests/CharacterInteractionTests.cpp
)
target_link_libraries(FrameFlowCharacterInteractionTests
    PRIVATE
        FrameFlowAnimation
        FrameFlowProcedural
)
set_target_properties(FrameFlowCharacterInteractionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME CharacterInteractionTests COMMAND FrameFlowCharacterInteractionTests)

add_executable(FrameFlowDependencyGraphTests
    tests/DependencyGraphTests.cpp
)
target_link_libraries(FrameFlowDependencyGraphTests
    PRIVATE
        FrameFlowCore
        FrameFlowVideo
)
set_target_properties(FrameFlowDependencyGraphTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME DependencyGraphTests COMMAND FrameFlowDependencyGraphTests)

add_executable(FrameFlowCartoonCharacterTests
    tests/CartoonCharacterTests.cpp
)
target_link_libraries(FrameFlowCartoonCharacterTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowCartoonCharacterTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME CartoonCharacterTests COMMAND FrameFlowCartoonCharacterTests)

add_executable(FrameFlowInstancedBatchTests
    tests/InstancedBatchTests.cpp
)
target_link_libraries(FrameFlowInstancedBatchTests
    PRIVATE
        FrameFlowRenderer
)
set_target_properties(FrameFlowInstancedBatchTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME InstancedBatchTests COMMAND FrameFlowInstancedBatchTests)

add_executable(FrameFlowNodeGraphTests
    tests/NodeGraphTests.cpp
)
target_link_libraries(FrameFlowNodeGraphTests
    PRIVATE
        FrameFlowProcedural
)
set_target_properties(FrameFlowNodeGraphTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME NodeGraphTests COMMAND FrameFlowNodeGraphTests)

add_executable(FrameFlowStoryProductionTests
    tests/StoryProductionTests.cpp
)
target_link_libraries(FrameFlowStoryProductionTests
    PRIVATE
        FrameFlowAI
        FrameFlowAudio
)
set_target_properties(FrameFlowStoryProductionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME StoryProductionTests COMMAND FrameFlowStoryProductionTests)

add_executable(FrameFlowTransformGizmoTests
    tests/TransformGizmoTests.cpp
)
target_link_libraries(FrameFlowTransformGizmoTests
    PRIVATE
        FrameFlowScene
)
set_target_properties(FrameFlowTransformGizmoTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME TransformGizmoTests COMMAND FrameFlowTransformGizmoTests)
