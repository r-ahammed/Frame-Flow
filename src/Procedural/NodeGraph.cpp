#include "Procedural/NodeGraph.hpp"

#include <algorithm>
#include <unordered_set>

namespace frameflow::procedural {

uint32_t ProceduralNodeGraph::AddNode(
    ProceduralNodeType type,
    std::string title,
    float paramA,
    float paramB
) {
    const uint32_t id = nextId_++;
    nodes_.push_back({id, type, std::move(title), paramA, paramB, 0.0f, 0.0f});
    return id;
}

bool ProceduralNodeGraph::AddLink(uint32_t fromNodeId, uint32_t toNodeId, int toInputSlot) {
    if (fromNodeId == toNodeId || FindNode(fromNodeId) == nullptr || FindNode(toNodeId) == nullptr) {
        return false;
    }
    // Prevent cycles: if toNodeId can already reach fromNodeId, adding from->to creates a cycle.
    if (HasPath(toNodeId, fromNodeId)) {
        return false;
    }

    // Replace existing link on same (toNodeId, toInputSlot)
    links_.erase(
        std::remove_if(links_.begin(), links_.end(), [&](const NodeLink& l) {
            return l.toNodeId == toNodeId && l.toInputSlot == toInputSlot;
        }),
        links_.end()
    );
    links_.push_back({nextId_++, fromNodeId, toNodeId, toInputSlot});
    return true;
}

bool ProceduralNodeGraph::HasPath(uint32_t fromNodeId, uint32_t targetNodeId) const {
    if (fromNodeId == targetNodeId) {
        return true;
    }
    std::unordered_set<uint32_t> visited;
    std::vector<uint32_t> stack{fromNodeId};
    while (!stack.empty()) {
        const uint32_t curr = stack.back();
        stack.pop_back();
        if (!visited.insert(curr).second) {
            continue;
        }
        for (const auto& link : links_) {
            if (link.fromNodeId == curr) {
                if (link.toNodeId == targetNodeId) {
                    return true;
                }
                stack.push_back(link.toNodeId);
            }
        }
    }
    return false;
}

bool ProceduralNodeGraph::Evaluate(float x, float z, float& outHeight) const {
    for (const auto& n : nodes_) {
        if (n.type == ProceduralNodeType::TerrainHeightOutput) {
            outHeight = EvaluateNodeRecursive(n.id, x, z);
            return true;
        }
    }
    return false;
}

void ProceduralNodeGraph::Clear() {
    nodes_.clear();
    links_.clear();
    nextId_ = 1;
}

const ProceduralNode* ProceduralNodeGraph::FindNode(uint32_t id) const {
    for (const auto& n : nodes_) {
        if (n.id == id) {
            return &n;
        }
    }
    return nullptr;
}

float ProceduralNodeGraph::EvaluateNodeRecursive(uint32_t nodeId, float x, float z) const {
    const ProceduralNode* node = FindNode(nodeId);
    if (node == nullptr) {
        return 0.0f;
    }

    auto evalInput = [&](int slot, float fallback) -> float {
        for (const auto& link : links_) {
            if (link.toNodeId == nodeId && link.toInputSlot == slot) {
                return EvaluateNodeRecursive(link.fromNodeId, x, z);
            }
        }
        return fallback;
    };

    switch (node->type) {
        case ProceduralNodeType::ConstantFloat:
            return node->paramA;

        case ProceduralNodeType::SeedNoise2D: {
            const PerlinNoise noise(static_cast<uint64_t>(std::max(0.0f, node->paramA)));
            const float freq = std::max(0.001f, node->paramB);
            return noise.Noise2D(x * freq, z * freq);
        }

        case ProceduralNodeType::Add:
            return evalInput(0, node->paramA) + evalInput(1, node->paramB);

        case ProceduralNodeType::Multiply:
            return evalInput(0, node->paramA) * evalInput(1, node->paramB);

        case ProceduralNodeType::Clamp01:
            return std::clamp(evalInput(0, node->paramA), 0.0f, 1.0f);

        case ProceduralNodeType::TerrainHeightOutput:
            return evalInput(0, 0.0f);
    }
    return 0.0f;
}

}  // namespace frameflow::procedural
