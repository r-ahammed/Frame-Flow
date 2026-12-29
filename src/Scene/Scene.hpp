#pragma once

#include "Core/Math.hpp"
#include "Scene/Camera.hpp"
#include "Scene/SceneObject.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace frameflow::scene {

struct Ray {
    math::Vec3 origin{0.0f};
    math::Vec3 direction{0.0f, 0.0f, -1.0f};
};

struct SceneDirectionalLight {
    math::Vec3 direction{-0.4f, -1.0f, -0.35f};
    math::Vec3 color{1.0f, 0.96f, 0.90f};
    float intensity = 1.0f;
    float ambientStrength = 0.20f;
};

struct ScenePointLight {
    math::Vec3 position{2.2f, 2.2f, 2.4f};
    math::Vec3 color{0.45f, 0.72f, 1.0f};
    float intensity = 1.5f;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

/**
 * @brief Owns scene objects, parent-child hierarchy, lights, and active camera.
 */
class Scene {
public:
    Scene() = default;
    ~Scene() = default;

    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;

    ObjectId CreateObject(const std::string& name, ObjectId parentId = kInvalidObjectId);
    bool DestroyObject(ObjectId id);
    bool ReparentObject(ObjectId childId, ObjectId newParentId);
    ObjectId DuplicateObject(ObjectId sourceId, bool recursive = true);
    ObjectId GroupObjects(const std::string& groupName, const std::vector<ObjectId>& objectIds);
    bool RenameObject(ObjectId id, const std::string& newName);
    void Clear();

    Ray ScreenPointToRay(float mouseX, float mouseY, float viewportWidth, float viewportHeight) const;
    ObjectId PickObject(const Ray& ray) const;

    SceneObject* FindObject(ObjectId id);
    const SceneObject* FindObject(ObjectId id) const;
    SceneObject* FindObjectByName(std::string_view name);
    const SceneObject* FindObjectByName(std::string_view name) const;

    bool IsDescendant(ObjectId ancestorId, ObjectId candidateId) const;
    void UpdateWorldTransforms();

    void SetSelectedObject(ObjectId id);
    ObjectId GetSelectedObject() const { return selectedObjectId_; }

    const std::vector<ObjectId>& GetRootObjectIds() const { return rootIds_; }
    size_t GetObjectCount() const { return objects_.size(); }

    Camera& GetActiveCamera() { return activeCamera_; }
    const Camera& GetActiveCamera() const { return activeCamera_; }

    SceneDirectionalLight& GetDirectionalLight() { return dirLight_; }
    const SceneDirectionalLight& GetDirectionalLight() const { return dirLight_; }

    ScenePointLight& GetPointLight() { return pointLight_; }
    const ScenePointLight& GetPointLight() const { return pointLight_; }

private:
    void DestroyObjectRecursive(ObjectId id);
    void UpdateWorldTransformRecursive(ObjectId id, const math::Mat4* parentWorld);
    ObjectId DuplicateObjectRecursive(ObjectId sourceId, ObjectId targetParentId, bool recursive);
    void DetachFromParentOrRoot(ObjectId id);

    std::unordered_map<ObjectId, std::unique_ptr<SceneObject>> objects_;
    std::vector<ObjectId> rootIds_;
    ObjectId selectedObjectId_ = kInvalidObjectId;
    ObjectId nextObjectId_ = 1;

    Camera activeCamera_;
    SceneDirectionalLight dirLight_;
    ScenePointLight pointLight_;
};

}  // namespace frameflow::scene
