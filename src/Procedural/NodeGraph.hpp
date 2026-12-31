#pragma once

#include "Procedural/Noise.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::procedural {

enum class ProceduralNodeType {
    ConstantFloat = 0,
    SeedNoise2D,
    Add,
    Multiply,
    Clamp01,
    TerrainHeightOutput
};

struct ProceduralNode {
    uint32_t id = 0;
    ProceduralNodeType type = ProceduralNodeType::ConstantFloat;
    std::string title;
    float paramA = 0.0f;
    float paramB = 1.0f;
    float posX = 0.0f;
    float posY = 0.0f;
};

struct NodeLink {
    uint32_t id = 0;
    uint32_t fromNodeId = 0;
    uint32_t toNodeId = 0;
    int toInputSlot = 0;
};

/**
 * @brief Cycle-checked DAG for node-based procedural generation (terrain,
 *        masks, and parametric animation curves).
 */
class ProceduralNodeGraph {
public:
    uint32_t AddNode(
        ProceduralNodeType type,
        std::string title,
        float paramA = 0.0f,
        float paramB = 1.0f
    );

    bool AddLink(uint32_t fromNodeId, uint32_t toNodeId, int toInputSlot = 0);
    bool HasPath(uint32_t fromNodeId, uint32_t targetNodeId) const;

    bool Evaluate(float x, float z, float& outHeight) const;

    const std::vector<ProceduralNode>& GetNodes() const noexcept { return nodes_; }
    const std::vector<NodeLink>& GetLinks() const noexcept { return links_; }
    void Clear();

private:
    const ProceduralNode* FindNode(uint32_t id) const;
    float EvaluateNodeRecursive(uint32_t nodeId, float x, float z) const;

    std::vector<ProceduralNode> nodes_;
    std::vector<NodeLink> links_;
    uint32_t nextId_ = 1;
};

}  // namespace frameflow::procedural
