#pragma once

#include "Scene/Scene.hpp"

#include <string>
#include <string_view>

namespace frameflow::scene {

/**
 * @brief Serializes and deserializes editable FRAMEFLOW scenes to/from JSON.
 */
class SceneSerializer {
public:
    static std::string SerializeToJsonString(const Scene& scene);
    static bool DeserializeFromJsonString(std::string_view jsonText, Scene& outScene);

    static bool SaveToFile(const Scene& scene, const std::string& filePath);
    static bool LoadFromFile(const std::string& filePath, Scene& outScene);
};

}  // namespace frameflow::scene
