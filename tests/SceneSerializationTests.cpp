#include "Scene/SceneSerializer.hpp"

#include <filesystem>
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
    using namespace frameflow::math;
    using namespace frameflow::scene;

    Scene original;
    original.GetActiveCamera().SetPosition(Vec3(1.0f, 2.5f, 7.0f));
    original.GetActiveCamera().SetYawPitch(-80.0f, -15.0f);
    original.GetDirectionalLight().intensity = 1.35f;
    original.GetPointLight().position = Vec3(-2.0f, 4.0f, 1.0f);

    const ObjectId parentId = original.CreateObject("HeroCube");
    auto* parent = original.FindObject(parentId);
    parent->transform.SetPosition(Vec3(2.0f, 1.0f, -1.0f));
    parent->transform.SetRotationDegrees(Vec3(15.0f, 45.0f, 0.0f));
    parent->render.meshType = PrimitiveMeshType::Cube;
    parent->render.baseColor = Vec3(0.8f, 0.4f, 0.2f);

    const ObjectId childId = original.CreateObject("ChildSphere", parentId);
    auto* child = original.FindObject(childId);
    child->transform.SetPosition(Vec3(0.0f, 2.0f, 0.0f));
    child->render.meshType = PrimitiveMeshType::Sphere;
    child->render.useCheckerTexture = true;

    original.SetSelectedObject(childId);
    original.UpdateWorldTransforms();

    const std::filesystem::path tempPath =
        std::filesystem::temp_directory_path() / "frameflow_scene_roundtrip_test.ffscene.json";

    Expect(SceneSerializer::SaveToFile(original, tempPath.string()), "SaveToFile succeeds");

    Scene loaded;
    Expect(SceneSerializer::LoadFromFile(tempPath.string(), loaded), "LoadFromFile succeeds");

    std::error_code ec;
    std::filesystem::remove(tempPath, ec);

    Expect(loaded.GetObjectCount() == 2, "Loaded scene has 2 objects");
    Expect(loaded.GetRootObjectIds().size() == 1, "Loaded scene has 1 root object");

    const SceneObject* loadedParent = loaded.FindObjectByName("HeroCube");
    const SceneObject* loadedChild = loaded.FindObjectByName("ChildSphere");
    Expect(loadedParent != nullptr && loadedChild != nullptr, "Loaded objects found by name");
    Expect(loadedChild->parentId == loadedParent->id, "Parent-child link preserved");
    Expect(loaded.GetSelectedObject() == loadedChild->id, "Selected object preserved");
    Expect(NearlyEqual(loadedParent->transform.GetPosition(), Vec3(2.0f, 1.0f, -1.0f), 1e-4f),
           "Parent position preserved");
    Expect(loadedChild->render.meshType == PrimitiveMeshType::Sphere && loadedChild->render.useCheckerTexture,
           "Child render properties preserved");
    Expect(NearlyEqual(loaded.GetActiveCamera().GetPosition(), Vec3(1.0f, 2.5f, 7.0f), 1e-4f),
           "Camera position preserved");
    Expect(NearlyEqual(loaded.GetDirectionalLight().intensity, 1.35f, 1e-4f),
           "Directional light intensity preserved");

    if (gFailures > 0) {
        std::cerr << "[SceneSerializationTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[SceneSerializationTests] All serialization assertions passed.\n";
    return 0;
}
