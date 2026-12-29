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

# Core module (logging, configuration, foundational utilities)
add_library(FrameFlowCore STATIC
    src/Core/Logger.cpp
)
target_link_libraries(FrameFlowCore
    PUBLIC
        FrameFlowBuildOptions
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

# Renderer module (GLAD loader, shaders, OpenGL rendering)
add_library(FrameFlowRenderer STATIC
    src/Renderer/Shader.cpp
    src/Renderer/Renderer.cpp
    external/glad/src/gl.c
)
target_include_directories(FrameFlowRenderer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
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
)

set_target_properties(FRAMEFLOW PROPERTIES
    OUTPUT_NAME "FRAMEFLOW"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
