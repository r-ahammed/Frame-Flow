#include "Assets/ModelImporter.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::assets;
    using namespace frameflow::math;

    const std::filesystem::path tempObj =
        std::filesystem::temp_directory_path() / "frameflow_test_quad.obj";

    {
        std::ofstream out(tempObj);
        out << "# FRAMEFLOW test quad\n"
            << "v -1.0 -1.0 0.0\n"
            << "v  1.0 -1.0 0.0\n"
            << "v  1.0  1.0 0.0\n"
            << "v -1.0  1.0 0.0\n"
            << "vt 0.0 0.0\n"
            << "vt 1.0 0.0\n"
            << "vt 1.0 1.0\n"
            << "vt 0.0 1.0\n"
            << "f 1/1 2/2 3/3 4/4\n";
    }

    ImportedModel model;
    const bool loaded = ModelImporter::LoadFromFile(tempObj.string(), model);

    std::error_code ec;
    std::filesystem::remove(tempObj, ec);

    Expect(loaded, "ModelImporter::LoadFromFile loads OBJ quad");
    Expect(model.meshes.size() == 1, "ImportedModel has 1 mesh");
    if (!model.meshes.empty()) {
        const auto& m = model.meshes[0];
        Expect(m.vertices.size() == 4, "Triangulated quad has 4 vertices");
        Expect(m.indices.size() == 6, "Triangulated quad has 6 indices (2 triangles)");
        Expect(NearlyEqual(m.vertices[0].normal, Vec3(0.0f, 0.0f, 1.0f), 1e-4f),
               "Assimp generated +Z smooth normal");
    }

    if (gFailures > 0) {
        std::cerr << "[ModelImporterTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[ModelImporterTests] All Assimp importer assertions passed.\n";
    return 0;
}
