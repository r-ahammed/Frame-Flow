#pragma once

#include "Core/Math.hpp"
#include "Renderer/Mesh.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::assets {

struct ImportedMeshData {
    std::string name;
    std::vector<renderer::Vertex> vertices;
    std::vector<uint32_t> indices;
    math::Vec3 diffuseColor{1.0f, 1.0f, 1.0f};
    std::string diffuseTexturePath;
};

struct ImportedModel {
    std::string sourcePath;
    std::vector<ImportedMeshData> meshes;
};

/**
 * @brief Imports 3D models (.obj, .gltf, .glb, .fbx, etc.) via Assimp with RAII cleanup.
 */
class ModelImporter {
public:
    static bool LoadFromFile(const std::string& filePath, ImportedModel& outModel);
};

}  // namespace frameflow::assets
