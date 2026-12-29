#include "Scene/Scene.hpp"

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

    Scene scene;
    scene.GetActiveCamera().SetPosition(Vec3(0.0f, 0.0f, 5.0f));
    scene.GetActiveCamera().LookAt(Vec3(0.0f, 0.0f, 0.0f));
    scene.GetActiveCamera().SetPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);

    const ObjectId centerId = scene.CreateObject("CenterCube");
    scene.FindObject(centerId)->render.meshType = PrimitiveMeshType::Cube;

    const ObjectId rightId = scene.CreateObject("RightSphere");
    scene.FindObject(rightId)->transform.SetPosition(Vec3(3.0f, 0.0f, 0.0f));
    scene.FindObject(rightId)->render.meshType = PrimitiveMeshType::Sphere;

    scene.UpdateWorldTransforms();

    // 1. Center screen ray picks CenterCube
    const Ray centerRay = scene.ScreenPointToRay(640.0f, 360.0f, 1280.0f, 720.0f);
    Expect(scene.PickObject(centerRay) == centerId, "Center ray picks CenterCube");

    // 2. Ray aimed at RightSphere picks RightSphere
    const Ray rightRay{Vec3(3.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, -1.0f)};
    Expect(scene.PickObject(rightRay) == rightId, "Ray at x=3 picks RightSphere");

    // 3. Miss ray returns kInvalidObjectId
    const Ray missRay{Vec3(0.0f, 20.0f, 5.0f), Vec3(0.0f, 0.0f, -1.0f)};
    Expect(scene.PickObject(missRay) == kInvalidObjectId, "Miss ray returns kInvalidObjectId");

    // 4. Grouping objects
    const ObjectId groupId = scene.GroupObjects("PropsGroup", {centerId, rightId});
    Expect(groupId != kInvalidObjectId, "GroupObjects creates valid group");
    Expect(scene.FindObject(groupId)->childrenIds.size() == 2, "Group contains both objects");
    Expect(scene.GetRootObjectIds().size() == 1, "Group is now the single root");

    if (gFailures > 0) {
        std::cerr << "[ScenePickingTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[ScenePickingTests] All picking & grouping assertions passed.\n";
    return 0;
}
