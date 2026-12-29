#pragma once

#include "Core/Math.hpp"

#include <array>
#include <cmath>

namespace frameflow::renderer {

struct FrustumPlane {
    math::Vec3 normal{0.0f, 1.0f, 0.0f};
    float distance = 0.0f;

    float SignedDistance(const math::Vec3& p) const {
        return math::Dot(normal, p) + distance;
    }
};

/**
 * @brief Six-plane view frustum extracted from ViewProjection matrix for fast sphere/AABB culling.
 */
class Frustum {
public:
    void ExtractFromViewProjection(const math::Mat4& vp) {
        // Gribb-Hartmann plane extraction (column-major GLM mat4)
        // Left
        planes_[0] = NormalizePlane(vp[0][3] + vp[0][0], vp[1][3] + vp[1][0], vp[2][3] + vp[2][0], vp[3][3] + vp[3][0]);
        // Right
        planes_[1] = NormalizePlane(vp[0][3] - vp[0][0], vp[1][3] - vp[1][0], vp[2][3] - vp[2][0], vp[3][3] - vp[3][0]);
        // Bottom
        planes_[2] = NormalizePlane(vp[0][3] + vp[0][1], vp[1][3] + vp[1][1], vp[2][3] + vp[2][1], vp[3][3] + vp[3][1]);
        // Top
        planes_[3] = NormalizePlane(vp[0][3] - vp[0][1], vp[1][3] - vp[1][1], vp[2][3] - vp[2][1], vp[3][3] - vp[3][1]);
        // Near
        planes_[4] = NormalizePlane(vp[0][3] + vp[0][2], vp[1][3] + vp[1][2], vp[2][3] + vp[2][2], vp[3][3] + vp[3][2]);
        // Far
        planes_[5] = NormalizePlane(vp[0][3] - vp[0][2], vp[1][3] - vp[1][2], vp[2][3] - vp[2][2], vp[3][3] - vp[3][2]);
    }

    bool IntersectsSphere(const math::Vec3& center, float radius) const {
        for (const auto& plane : planes_) {
            if (plane.SignedDistance(center) < -radius) {
                return false;
            }
        }
        return true;
    }

private:
    static FrustumPlane NormalizePlane(float a, float b, float c, float d) {
        const float len = std::sqrt(a * a + b * b + c * c);
        if (len <= math::kEpsilon) {
            return {};
        }
        const float inv = 1.0f / len;
        return {{a * inv, b * inv, c * inv}, d * inv};
    }

    std::array<FrustumPlane, 6> planes_{};
};

}  // namespace frameflow::renderer
