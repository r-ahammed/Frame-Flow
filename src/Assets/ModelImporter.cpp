#include "Assets/ModelImporter.hpp"
#include "Core/Logger.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <filesystem>

namespace frameflow::assets {

namespace {

void ProcessNode(
    const aiNode* node,
    const aiScene* scene,
    const std::filesystem::path& baseDir,
    std::vector<ImportedMeshData>& outMeshes
) {
    for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
        const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        ImportedMeshData data{};
        data.name = mesh->mName.C_Str();
        data.vertices.reserve(mesh->mNumVertices);

        for (unsigned int v = 0; v < mesh->mNumVertices; ++v) {
            renderer::Vertex vert{};
            vert.position = math::Vec3(mesh->mVertices[v].x, mesh->mVertices[v].y, mesh->mVertices[v].z);

            if (mesh->HasNormals()) {
                vert.normal = math::Vec3(mesh->mNormals[v].x, mesh->mNormals[v].y, mesh->mNormals[v].z);
            }

            if (mesh->mTextureCoords[0] != nullptr) {
                vert.texCoord = math::Vec2(mesh->mTextureCoords[0][v].x, mesh->mTextureCoords[0][v].y);
            }

            if (mesh->HasVertexColors(0)) {
                vert.color = math::Vec3(mesh->mColors[0][v].r, mesh->mColors[0][v].g, mesh->mColors[0][v].b);
            }

            if (mesh->HasTangentsAndBitangents()) {
                vert.tangent = math::Vec3(mesh->mTangents[v].x, mesh->mTangents[v].y, mesh->mTangents[v].z);
            }

            data.vertices.push_back(vert);
        }

        for (unsigned int f = 0; f < mesh->mNumFaces; ++f) {
            const aiFace& face = mesh->mFaces[f];
            for (unsigned int idx = 0; idx < face.mNumIndices; ++idx) {
                data.indices.push_back(face.mIndices[idx]);
            }
        }

        if (mesh->mMaterialIndex < scene->mNumMaterials) {
            const aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];
            aiColor4D diffuse(1.0f, 1.0f, 1.0f, 1.0f);
            if (AI_SUCCESS == aiGetMaterialColor(mat, AI_MATKEY_COLOR_DIFFUSE, &diffuse)) {
                data.diffuseColor = math::Vec3(diffuse.r, diffuse.g, diffuse.b);
            }
            if (mat->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
                aiString texPath;
                if (AI_SUCCESS == mat->GetTexture(aiTextureType_DIFFUSE, 0, &texPath)) {
                    data.diffuseTexturePath = (baseDir / texPath.C_Str()).string();
                }
            }
        }

        outMeshes.push_back(std::move(data));
    }

    for (unsigned int c = 0; c < node->mNumChildren; ++c) {
        ProcessNode(node->mChildren[c], scene, baseDir, outMeshes);
    }
}

}  // namespace

bool ModelImporter::LoadFromFile(const std::string& filePath, ImportedModel& outModel) {
    outModel = {};
    outModel.sourcePath = filePath;

    Assimp::Importer importer;
    constexpr unsigned int kFlags =
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_CalcTangentSpace |
        aiProcess_JoinIdenticalVertices;

    const aiScene* scene = importer.ReadFile(filePath, kFlags);
    if (scene == nullptr || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || scene->mRootNode == nullptr) {
        core::LogError("Assets", std::string("Assimp failed to load '") + filePath + "': " + importer.GetErrorString());
        return false;
    }

    const std::filesystem::path baseDir = std::filesystem::path(filePath).parent_path();
    ProcessNode(scene->mRootNode, scene, baseDir, outModel.meshes);

    core::LogInfo(
        "Assets",
        "Imported '" + filePath + "' (" + std::to_string(outModel.meshes.size()) + " mesh(es))."
    );
    return !outModel.meshes.empty();
}

}  // namespace frameflow::assets
