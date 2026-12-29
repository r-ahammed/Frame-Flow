cmake_minimum_required(VERSION 3.20)

project(FRAMEFLOW
    VERSION 0.1.0
    DESCRIPTION "FRAMEFLOW native procedural video-generation engine and editor"
    LANGUAGES CXX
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

add_executable(FRAMEFLOW
    src/main.cpp
    src/Core/Application.cpp
    src/Platform/Window.cpp
)

target_include_directories(FRAMEFLOW
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(FRAMEFLOW
    PRIVATE
        glfw
)

if(MSVC)
    target_compile_options(FRAMEFLOW PRIVATE /W4)
else()
    target_compile_options(FRAMEFLOW PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(FRAMEFLOW PROPERTIES
    OUTPUT_NAME "FRAMEFLOW"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
