#include "Renderer/InstancedBatch.hpp"

#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cstddef>

namespace frameflow::renderer {

namespace {

constexpr const char* kInstancedVertexShader = R"(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in vec3 aColor;
layout (location = 5) in mat4 aInstanceModel;
layout (location = 9) in vec4 aInstanceColor;

uniform mat4 uViewProjection;

out vec3 vNormal;
out vec4 vColor;

void main() {
    mat3 normalMat = transpose(inverse(mat3(aInstanceModel)));
    vNormal = normalize(normalMat * aNormal);
    vColor = vec4(aColor * aInstanceColor.rgb, aInstanceColor.a);
    gl_Position = uViewProjection * aInstanceModel * vec4(aPos, 1.0);
}
)";

constexpr const char* kInstancedFragmentShader = R"(
#version 450 core
in vec3 vNormal;
in vec4 vColor;
out vec4 FragColor;

void main() {
    vec3 lightDir = normalize(vec3(0.4, 1.0, 0.35));
    float diff = max(dot(normalize(vNormal), lightDir), 0.25);
    FragColor = vec4(vColor.rgb * diff, vColor.a);
}
)";

}  // namespace

InstancedBatch::InstancedBatch(std::size_t maxInstances)
    : maxInstances_(std::max<std::size_t>(1, maxInstances)) {
    uploadScratch_.reserve(maxInstances_);
}

InstancedBatch::~InstancedBatch() {
    DestroyGpuResources();
}

InstancedBatchStats InstancedBatch::FilterVisibleInstances(
    const Frustum& frustum,
    const std::vector<InstanceData>& allInstances,
    std::vector<InstanceData>& outVisible
) {
    outVisible.clear();
    for (const auto& inst : allInstances) {
        const math::Vec3 worldCenter(inst.modelMatrix[3]);
        if (frustum.IntersectsSphere(worldCenter, std::max(0.05f, inst.boundingRadius))) {
            outVisible.push_back(inst);
        }
    }

    InstancedBatchStats stats;
    stats.totalInstances = allInstances.size();
    stats.visibleInstances = outVisible.size();
    stats.culledInstances = stats.totalInstances - stats.visibleInstances;
    stats.drawCallsSaved = (stats.visibleInstances > 0) ? (stats.visibleInstances - 1) : 0;
    return stats;
}

bool InstancedBatch::CreateGpuResources(const Mesh& targetMesh) {
    if (gpuReady_) {
        return true;
    }
    if (!targetMesh.IsValid()) {
        return false;
    }
    if (!instancedShader_.CompileFromSource(kInstancedVertexShader, kInstancedFragmentShader)) {
        return false;
    }

    glGenBuffers(1, &instanceVbo_);
    glBindVertexArray(targetMesh.GetVaoId());
    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo_);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(maxInstances_ * sizeof(GpuInstancePayload)),
                 nullptr,
                 GL_STREAM_DRAW);

    const std::size_t vec4Size = sizeof(math::Vec4);
    for (int col = 0; col < 4; ++col) {
        const GLuint loc = static_cast<GLuint>(5 + col);
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, sizeof(GpuInstancePayload),
                              reinterpret_cast<void*>(static_cast<std::uintptr_t>(col) * vec4Size));
        glVertexAttribDivisor(loc, 1);
    }

    glEnableVertexAttribArray(9);
    glVertexAttribPointer(9, 4, GL_FLOAT, GL_FALSE, sizeof(GpuInstancePayload),
                          reinterpret_cast<void*>(offsetof(GpuInstancePayload, color)));
    glVertexAttribDivisor(9, 1);

    glBindVertexArray(0);
    gpuReady_ = true;
    return true;
}

void InstancedBatch::DestroyGpuResources() {
    if (instanceVbo_ != 0) {
        glDeleteBuffers(1, &instanceVbo_);
        instanceVbo_ = 0;
    }
    instancedShader_.Shutdown();
    gpuReady_ = false;
}

void InstancedBatch::Draw(
    const Mesh& targetMesh,
    const std::vector<InstanceData>& visibleInstances,
    const math::Mat4& viewProjection
) {
    if (!gpuReady_ || !targetMesh.IsValid() || visibleInstances.empty()) {
        return;
    }

    const std::size_t count = std::min(visibleInstances.size(), maxInstances_);
    uploadScratch_.clear();
    for (std::size_t i = 0; i < count; ++i) {
        uploadScratch_.push_back({visibleInstances[i].modelMatrix, visibleInstances[i].colorTint});
    }

    instancedShader_.Bind();
    instancedShader_.SetMat4("uViewProjection", glm::value_ptr(viewProjection));

    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo_);
    glBufferSubData(GL_ARRAY_BUFFER,
                    0,
                    static_cast<GLsizeiptr>(uploadScratch_.size() * sizeof(GpuInstancePayload)),
                    uploadScratch_.data());

    targetMesh.DrawInstanced(static_cast<uint32_t>(uploadScratch_.size()));
    instancedShader_.Unbind();
}

}  // namespace frameflow::renderer
