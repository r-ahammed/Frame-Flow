#include "Scene/Scene.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace frameflow::scene {

ObjectId Scene::CreateObject(const std::string& name, ObjectId parentId) {
    ObjectId resolvedParent = kInvalidObjectId;
    if (parentId != kInvalidObjectId && FindObject(parentId) != nullptr) {
        resolvedParent = parentId;
    }

    auto obj = std::make_unique<SceneObject>();
    const ObjectId newId = nextObjectId_++;
    obj->id = newId;
    obj->name = name;
    obj->parentId = resolvedParent;

    objects_.emplace(newId, std::move(obj));

    if (resolvedParent != kInvalidObjectId) {
        objects_[resolvedParent]->childrenIds.push_back(newId);
    } else {
        rootIds_.push_back(newId);
    }

    return newId;
}

bool Scene::DestroyObject(ObjectId id) {
    if (FindObject(id) == nullptr) {
        return false;
    }

    DetachFromParentOrRoot(id);
    DestroyObjectRecursive(id);
    return true;
}

bool Scene::ReparentObject(ObjectId childId, ObjectId newParentId) {
    SceneObject* child = FindObject(childId);
    if (child == nullptr) {
        return false;
    }

    if (newParentId == childId) {
        return false;
    }

    if (newParentId != kInvalidObjectId) {
        if (FindObject(newParentId) == nullptr || IsDescendant(childId, newParentId)) {
            return false;
        }
    }

    if (child->parentId == newParentId) {
        return true;
    }

    DetachFromParentOrRoot(childId);
    child->parentId = newParentId;
    child->transform.MarkWorldDirty();

    if (newParentId != kInvalidObjectId) {
        objects_[newParentId]->childrenIds.push_back(childId);
    } else {
        rootIds_.push_back(childId);
    }

    return true;
}

ObjectId Scene::DuplicateObject(ObjectId sourceId, bool recursive) {
    const SceneObject* src = FindObject(sourceId);
    if (src == nullptr) {
        return kInvalidObjectId;
    }
    return DuplicateObjectRecursive(sourceId, src->parentId, recursive);
}

ObjectId Scene::GroupObjects(const std::string& groupName, const std::vector<ObjectId>& objectIds) {
    const ObjectId groupId = CreateObject(groupName.empty() ? "Group" : groupName);
    for (ObjectId id : objectIds) {
        if (id != groupId && FindObject(id) != nullptr) {
            ReparentObject(id, groupId);
        }
    }
    return groupId;
}

bool Scene::RenameObject(ObjectId id, const std::string& newName) {
    SceneObject* obj = FindObject(id);
    if (obj == nullptr || newName.empty()) {
        return false;
    }
    obj->name = newName;
    return true;
}

void Scene::Clear() {
    objects_.clear();
    rootIds_.clear();
    selectedObjectId_ = kInvalidObjectId;
}

Ray Scene::ScreenPointToRay(float mouseX, float mouseY, float viewportWidth, float viewportHeight) const {
    const float w = (viewportWidth > 0.0f) ? viewportWidth : 1.0f;
    const float h = (viewportHeight > 0.0f) ? viewportHeight : 1.0f;

    const float ndcX = (2.0f * mouseX) / w - 1.0f;
    const float ndcY = 1.0f - (2.0f * mouseY) / h;

    const math::Mat4 invVP = glm::inverse(activeCamera_.GetViewProjectionMatrix());
    math::Vec4 nearPoint = invVP * math::Vec4(ndcX, ndcY, -1.0f, 1.0f);
    math::Vec4 farPoint = invVP * math::Vec4(ndcX, ndcY, 1.0f, 1.0f);

    if (std::fabs(nearPoint.w) > math::kEpsilon) {
        nearPoint /= nearPoint.w;
    }
    if (std::fabs(farPoint.w) > math::kEpsilon) {
        farPoint /= farPoint.w;
    }

    Ray ray{};
    ray.origin = math::Vec3(nearPoint);
    ray.direction = math::Normalize(math::Vec3(farPoint) - math::Vec3(nearPoint));
    return ray;
}

ObjectId Scene::PickObject(const Ray& ray) const {
    ObjectId bestId = kInvalidObjectId;
    float closestT = std::numeric_limits<float>::max();

    for (const auto& [id, obj] : objects_) {
        if (!obj->enabled || !obj->render.visible || obj->render.meshType == PrimitiveMeshType::None) {
            continue;
        }
        // Skip large ground planes if smaller objects are being picked, or use tighter radius
        const math::Mat4& world = obj->transform.GetWorldMatrix();
        const math::Vec3 center(world[3]);
        const float sx = math::Length(math::Vec3(world[0]));
        const float sy = math::Length(math::Vec3(world[1]));
        const float sz = math::Length(math::Vec3(world[2]));
        const float maxScale = std::max({sx, sy, sz, 0.1f});

        float baseRadius = 0.65f;
        if (obj->render.meshType == PrimitiveMeshType::Sphere) {
            baseRadius = 0.5f;
        } else if (obj->render.meshType == PrimitiveMeshType::Plane) {
            continue;  // Keep floor plane unpickable by default bounding-sphere raycast
        }

        const float radius = baseRadius * maxScale;
        const math::Vec3 oc = ray.origin - center;
        const float b = math::Dot(oc, ray.direction);
        const float c = math::Dot(oc, oc) - radius * radius;
        const float discriminant = b * b - c;
        if (discriminant < 0.0f) {
            continue;
        }

        const float sqrtD = std::sqrt(discriminant);
        float t = -b - sqrtD;
        if (t < 0.0f) {
            t = -b + sqrtD;
        }
        if (t >= 0.0f && t < closestT) {
            closestT = t;
            bestId = id;
        }
    }

    return bestId;
}

SceneObject* Scene::FindObject(ObjectId id) {
    auto it = objects_.find(id);
    return (it != objects_.end()) ? it->second.get() : nullptr;
}

const SceneObject* Scene::FindObject(ObjectId id) const {
    auto it = objects_.find(id);
    return (it != objects_.end()) ? it->second.get() : nullptr;
}

SceneObject* Scene::FindObjectByName(std::string_view name) {
    for (auto& [id, obj] : objects_) {
        if (obj->name == name) {
            return obj.get();
        }
    }
    return nullptr;
}

const SceneObject* Scene::FindObjectByName(std::string_view name) const {
    for (const auto& [id, obj] : objects_) {
        if (obj->name == name) {
            return obj.get();
        }
    }
    return nullptr;
}

bool Scene::IsDescendant(ObjectId ancestorId, ObjectId candidateId) const {
    const SceneObject* current = FindObject(candidateId);
    while (current != nullptr && current->parentId != kInvalidObjectId) {
        if (current->parentId == ancestorId) {
            return true;
        }
        current = FindObject(current->parentId);
    }
    return false;
}

void Scene::UpdateWorldTransforms() {
    for (ObjectId rootId : rootIds_) {
        UpdateWorldTransformRecursive(rootId, nullptr);
    }
}

void Scene::SetSelectedObject(ObjectId id) {
    if (id == kInvalidObjectId || FindObject(id) != nullptr) {
        selectedObjectId_ = id;
    }
}

void Scene::DestroyObjectRecursive(ObjectId id) {
    SceneObject* obj = FindObject(id);
    if (obj == nullptr) {
        return;
    }

    // Copy children list because recursive destruction mutates objects_.
    const std::vector<ObjectId> children = obj->childrenIds;
    for (ObjectId childId : children) {
        DestroyObjectRecursive(childId);
    }

    if (selectedObjectId_ == id) {
        selectedObjectId_ = kInvalidObjectId;
    }

    objects_.erase(id);
}

void Scene::UpdateWorldTransformRecursive(ObjectId id, const math::Mat4* parentWorld) {
    SceneObject* obj = FindObject(id);
    if (obj == nullptr) {
        return;
    }

    obj->transform.UpdateWorldMatrix(parentWorld);
    const math::Mat4& myWorld = obj->transform.GetWorldMatrix();

    for (ObjectId childId : obj->childrenIds) {
        UpdateWorldTransformRecursive(childId, &myWorld);
    }
}

ObjectId Scene::DuplicateObjectRecursive(ObjectId sourceId, ObjectId targetParentId, bool recursive) {
    const SceneObject* src = FindObject(sourceId);
    if (src == nullptr) {
        return kInvalidObjectId;
    }

    const ObjectId copyId = CreateObject(src->name + " Copy", targetParentId);
    SceneObject* copy = FindObject(copyId);
    copy->enabled = src->enabled;
    copy->transform = src->transform;
    copy->transform.MarkWorldDirty();
    copy->render = src->render;

    if (recursive) {
        // Snapshot childrenIds before mutating objects_
        const std::vector<ObjectId> srcChildren = src->childrenIds;
        for (ObjectId childId : srcChildren) {
            DuplicateObjectRecursive(childId, copyId, true);
        }
    }

    return copyId;
}

void Scene::DetachFromParentOrRoot(ObjectId id) {
    SceneObject* obj = FindObject(id);
    if (obj == nullptr) {
        return;
    }

    if (obj->parentId != kInvalidObjectId) {
        if (SceneObject* parent = FindObject(obj->parentId)) {
            auto& siblings = parent->childrenIds;
            siblings.erase(std::remove(siblings.begin(), siblings.end(), id), siblings.end());
        }
        obj->parentId = kInvalidObjectId;
    } else {
        rootIds_.erase(std::remove(rootIds_.begin(), rootIds_.end(), id), rootIds_.end());
    }
}

}  // namespace frameflow::scene
