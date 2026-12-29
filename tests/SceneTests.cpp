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

    // 1. Object creation & lookup
    const ObjectId parentId = scene.CreateObject("ParentCube");
    const ObjectId childId = scene.CreateObject("ChildCube", parentId);
    const ObjectId grandChildId = scene.CreateObject("GrandChildSphere", childId);

    Expect(scene.GetObjectCount() == 3, "Scene has 3 objects");
    Expect(scene.GetRootObjectIds().size() == 1, "Scene has 1 root object");
    Expect(scene.FindObjectByName("ChildCube") != nullptr, "FindObjectByName locates ChildCube");

    // 2. Hierarchical world transform propagation
    scene.FindObject(parentId)->transform.SetPosition(Vec3(10.0f, 0.0f, 0.0f));
    scene.FindObject(childId)->transform.SetPosition(Vec3(0.0f, 5.0f, 0.0f));
    scene.FindObject(grandChildId)->transform.SetPosition(Vec3(0.0f, 0.0f, -2.0f));
    scene.UpdateWorldTransforms();

    const Vec4 gcOrigin = scene.FindObject(grandChildId)->transform.GetWorldMatrix() * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(gcOrigin, Vec4(10.0f, 5.0f, -2.0f, 1.0f), 1e-4f),
           "Grandchild world position composes parent + child + local");

    // 3. Cycle prevention on reparent
    Expect(!scene.ReparentObject(parentId, grandChildId), "Reparenting ancestor under descendant is rejected");
    Expect(!scene.ReparentObject(childId, childId), "Reparenting object under itself is rejected");

    // 4. Valid reparent to root
    Expect(scene.ReparentObject(childId, kInvalidObjectId), "Reparenting ChildCube to root succeeds");
    Expect(scene.GetRootObjectIds().size() == 2, "Root count becomes 2 after reparent");
    scene.UpdateWorldTransforms();
    const Vec4 childRootOrigin = scene.FindObject(childId)->transform.GetWorldMatrix() * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(childRootOrigin, Vec4(0.0f, 5.0f, 0.0f, 1.0f), 1e-4f),
           "Reparented ChildCube world position no longer includes ParentCube offset");

    // 5. Duplication & recursive destruction
    const ObjectId dupId = scene.DuplicateObject(childId, true);
    Expect(dupId != kInvalidObjectId, "DuplicateObject succeeds");
    Expect(scene.GetObjectCount() == 5, "Duplicating ChildCube + GrandChildSphere yields 5 objects");

    scene.SetSelectedObject(dupId);
    Expect(scene.GetSelectedObject() == dupId, "Selection tracks duplicated object");
    Expect(scene.DestroyObject(dupId), "DestroyObject removes duplicated subtree");
    Expect(scene.GetObjectCount() == 3, "Object count returns to 3 after recursive delete");
    Expect(scene.GetSelectedObject() == kInvalidObjectId, "Selection clears when selected object is destroyed");

    if (gFailures > 0) {
        std::cerr << "[SceneTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[SceneTests] All scene & hierarchy assertions passed.\n";
    return 0;
}
