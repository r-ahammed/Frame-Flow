#include "Procedural/NodeGraph.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace frameflow::procedural;

    ProceduralNodeGraph graph;
    const uint32_t noiseId = graph.AddNode(ProceduralNodeType::SeedNoise2D, "Perlin", 1337.0f, 0.15f);
    const uint32_t ampId = graph.AddNode(ProceduralNodeType::ConstantFloat, "Amplitude", 6.0f);
    const uint32_t mulId = graph.AddNode(ProceduralNodeType::Multiply, "Scale");
    const uint32_t outId = graph.AddNode(ProceduralNodeType::TerrainHeightOutput, "HeightOut");

    assert(graph.AddLink(noiseId, mulId, 0));
    assert(graph.AddLink(ampId, mulId, 1));
    assert(graph.AddLink(mulId, outId, 0));

    // Cycle rejection check
    assert(!graph.AddLink(outId, noiseId, 0));

    float h1 = 0.0f;
    float h2 = 0.0f;
    assert(graph.Evaluate(3.2f, -4.5f, h1));
    assert(graph.Evaluate(3.2f, -4.5f, h2));
    assert(std::fabs(h1 - h2) < 1e-6f);  // Deterministic

    std::cout << "[PASS] NodeGraphTests passed." << std::endl;
    return 0;
}
