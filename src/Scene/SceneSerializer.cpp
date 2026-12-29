#include "Scene/SceneSerializer.hpp"
#include "Core/Logger.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>

namespace frameflow::scene {

namespace {

using json = nlohmann::json;

json Vec3ToJson(const math::Vec3& v) {
    return json::array({v.x, v.y, v.z});
}

math::Vec3 JsonToVec3(const json& j, const math::Vec3& fallback = math::Vec3(0.0f)) {
    if (!j.is_array() || j.size() != 3) {
        return fallback;
    }
    return math::Vec3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>());
}

const char* MeshTypeToString(PrimitiveMeshType type) {
    switch (type) {
        case PrimitiveMeshType::Cube:
            return "Cube";
        case PrimitiveMeshType::Sphere:
            return "Sphere";
        case PrimitiveMeshType::Plane:
            return "Plane";
        case PrimitiveMeshType::Quad:
            return "Quad";
        case PrimitiveMeshType::None:
            return "None";
    }
    return "None";
}

PrimitiveMeshType StringToMeshType(const std::string& s) {
    if (s == "Cube") return PrimitiveMeshType::Cube;
    if (s == "Sphere") return PrimitiveMeshType::Sphere;
    if (s == "Plane") return PrimitiveMeshType::Plane;
    if (s == "Quad") return PrimitiveMeshType::Quad;
    return PrimitiveMeshType::None;
}

void CollectObjectsPreOrder(const Scene& scene, ObjectId id, std::vector<const SceneObject*>& out) {
    const SceneObject* obj = scene.FindObject(id);
    if (obj == nullptr) {
        return;
    }
    out.push_back(obj);
    for (ObjectId childId : obj->childrenIds) {
        CollectObjectsPreOrder(scene, childId, out);
    }
}

}  // namespace

std::string SceneSerializer::SerializeToJsonString(const Scene& scene) {
    json root;
    root["schemaVersion"] = 1;

    const Camera& cam = scene.GetActiveCamera();
    root["camera"] = {
        {"position", Vec3ToJson(cam.GetPosition())},
        {"yawDegrees", cam.GetYawDegrees()},
        {"pitchDegrees", cam.GetPitchDegrees()},
        {"projectionType", cam.GetProjectionType() == ProjectionType::Perspective ? "Perspective" : "Orthographic"},
        {"fovDegrees", cam.GetFovDegrees()},
        {"orthoSize", cam.GetOrthoSize()},
        {"aspectRatio", cam.GetAspectRatio()},
        {"nearClip", cam.GetNearClip()},
        {"farClip", cam.GetFarClip()}
    };

    const auto& dir = scene.GetDirectionalLight();
    root["directionalLight"] = {
        {"direction", Vec3ToJson(dir.direction)},
        {"color", Vec3ToJson(dir.color)},
        {"intensity", dir.intensity},
        {"ambientStrength", dir.ambientStrength}
    };

    const auto& pt = scene.GetPointLight();
    root["pointLight"] = {
        {"position", Vec3ToJson(pt.position)},
        {"color", Vec3ToJson(pt.color)},
        {"intensity", pt.intensity},
        {"constant", pt.constant},
        {"linear", pt.linear},
        {"quadratic", pt.quadratic}
    };

    root["selectedObjectId"] = scene.GetSelectedObject();

    std::vector<const SceneObject*> ordered;
    ordered.reserve(scene.GetObjectCount());
    for (ObjectId rootId : scene.GetRootObjectIds()) {
        CollectObjectsPreOrder(scene, rootId, ordered);
    }

    json objectsJson = json::array();
    for (const SceneObject* obj : ordered) {
        objectsJson.push_back({
            {"id", obj->id},
            {"name", obj->name},
            {"enabled", obj->enabled},
            {"parentId", obj->parentId},
            {"transform", {
                {"position", Vec3ToJson(obj->transform.GetPosition())},
                {"rotationDegrees", Vec3ToJson(obj->transform.GetRotationDegrees())},
                {"scale", Vec3ToJson(obj->transform.GetScale())}
            }},
            {"render", {
                {"visible", obj->render.visible},
                {"meshType", MeshTypeToString(obj->render.meshType)},
                {"baseColor", Vec3ToJson(obj->render.baseColor)},
                {"specularStrength", obj->render.specularStrength},
                {"shininess", obj->render.shininess},
                {"useVertexColor", obj->render.useVertexColor},
                {"useCheckerTexture", obj->render.useCheckerTexture}
            }}
        });
    }
    root["objects"] = std::move(objectsJson);

    return root.dump(2);
}

bool SceneSerializer::DeserializeFromJsonString(std::string_view jsonText, Scene& outScene) {
    try {
        const json root = json::parse(jsonText.begin(), jsonText.end());
        if (!root.is_object()) {
            core::LogError("Scene", "Scene JSON root is not an object.");
            return false;
        }

        outScene.Clear();

        if (root.contains("camera") && root["camera"].is_object()) {
            const auto& c = root["camera"];
            Camera& cam = outScene.GetActiveCamera();
            cam.SetPosition(JsonToVec3(c.value("position", json::array()), math::Vec3(0.0f, 1.4f, 5.2f)));
            cam.SetYawPitch(c.value("yawDegrees", -90.0f), c.value("pitchDegrees", 0.0f));
            const std::string projType = c.value("projectionType", std::string("Perspective"));
            if (projType == "Orthographic") {
                cam.SetOrthographic(
                    c.value("orthoSize", 10.0f),
                    c.value("aspectRatio", 16.0f / 9.0f),
                    c.value("nearClip", 0.1f),
                    c.value("farClip", 100.0f)
                );
            } else {
                cam.SetPerspective(
                    c.value("fovDegrees", 45.0f),
                    c.value("aspectRatio", 16.0f / 9.0f),
                    c.value("nearClip", 0.1f),
                    c.value("farClip", 100.0f)
                );
            }
        }

        if (root.contains("directionalLight") && root["directionalLight"].is_object()) {
            const auto& d = root["directionalLight"];
            auto& dir = outScene.GetDirectionalLight();
            dir.direction = JsonToVec3(d.value("direction", json::array()), dir.direction);
            dir.color = JsonToVec3(d.value("color", json::array()), dir.color);
            dir.intensity = d.value("intensity", dir.intensity);
            dir.ambientStrength = d.value("ambientStrength", dir.ambientStrength);
        }

        if (root.contains("pointLight") && root["pointLight"].is_object()) {
            const auto& p = root["pointLight"];
            auto& pt = outScene.GetPointLight();
            pt.position = JsonToVec3(p.value("position", json::array()), pt.position);
            pt.color = JsonToVec3(p.value("color", json::array()), pt.color);
            pt.intensity = p.value("intensity", pt.intensity);
            pt.constant = p.value("constant", pt.constant);
            pt.linear = p.value("linear", pt.linear);
            pt.quadratic = p.value("quadratic", pt.quadratic);
        }

        std::unordered_map<ObjectId, ObjectId> oldToNewId;
        struct PendingParent {
            ObjectId newId;
            ObjectId oldParentId;
        };
        std::vector<PendingParent> pendingParents;

        if (root.contains("objects") && root["objects"].is_array()) {
            for (const auto& item : root["objects"]) {
                const ObjectId oldId = item.value("id", kInvalidObjectId);
                const std::string name = item.value("name", std::string("Object"));
                const ObjectId newId = outScene.CreateObject(name);
                if (oldId != kInvalidObjectId) {
                    oldToNewId[oldId] = newId;
                }

                SceneObject* obj = outScene.FindObject(newId);
                obj->enabled = item.value("enabled", true);

                const ObjectId oldParentId = item.value("parentId", kInvalidObjectId);
                if (oldParentId != kInvalidObjectId) {
                    pendingParents.push_back({newId, oldParentId});
                }

                if (item.contains("transform") && item["transform"].is_object()) {
                    const auto& t = item["transform"];
                    obj->transform.SetPosition(JsonToVec3(t.value("position", json::array()), math::Vec3(0.0f)));
                    obj->transform.SetRotationDegrees(JsonToVec3(t.value("rotationDegrees", json::array()), math::Vec3(0.0f)));
                    obj->transform.SetScale(JsonToVec3(t.value("scale", json::array()), math::Vec3(1.0f)));
                }

                if (item.contains("render") && item["render"].is_object()) {
                    const auto& r = item["render"];
                    obj->render.visible = r.value("visible", true);
                    obj->render.meshType = StringToMeshType(r.value("meshType", std::string("None")));
                    obj->render.baseColor = JsonToVec3(r.value("baseColor", json::array()), math::Vec3(1.0f));
                    obj->render.specularStrength = r.value("specularStrength", 0.5f);
                    obj->render.shininess = r.value("shininess", 32.0f);
                    obj->render.useVertexColor = r.value("useVertexColor", true);
                    obj->render.useCheckerTexture = r.value("useCheckerTexture", false);
                }
            }
        }

        for (const auto& link : pendingParents) {
            auto it = oldToNewId.find(link.oldParentId);
            if (it != oldToNewId.end()) {
                outScene.ReparentObject(link.newId, it->second);
            }
        }

        const ObjectId oldSelected = root.value("selectedObjectId", kInvalidObjectId);
        if (auto it = oldToNewId.find(oldSelected); it != oldToNewId.end()) {
            outScene.SetSelectedObject(it->second);
        }

        outScene.UpdateWorldTransforms();
        return true;
    } catch (const std::exception& e) {
        core::LogError("Scene", std::string("Failed to parse scene JSON: ") + e.what());
        return false;
    }
}

bool SceneSerializer::SaveToFile(const Scene& scene, const std::string& filePath) {
    std::ofstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        core::LogError("Scene", "Failed to open scene file for writing: " + filePath);
        return false;
    }
    file << SerializeToJsonString(scene);
    return file.good();
}

bool SceneSerializer::LoadFromFile(const std::string& filePath, Scene& outScene) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        core::LogError("Scene", "Failed to open scene file for reading: " + filePath);
        return false;
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return DeserializeFromJsonString(buffer.str(), outScene);
}

}  // namespace frameflow::scene
