#include "Core/Math.hpp"

#include <cmath>

namespace frameflow::math {

float Radians(float degrees) {
    return glm::radians(degrees);
}

float Degrees(float radians) {
    return glm::degrees(radians);
}

float Dot(const Vec2& a, const Vec2& b) {
    return glm::dot(a, b);
}

float Dot(const Vec3& a, const Vec3& b) {
    return glm::dot(a, b);
}

float Dot(const Vec4& a, const Vec4& b) {
    return glm::dot(a, b);
}

Vec3 Cross(const Vec3& a, const Vec3& b) {
    return glm::cross(a, b);
}

float LengthSquared(const Vec2& v) {
    return glm::dot(v, v);
}

float LengthSquared(const Vec3& v) {
    return glm::dot(v, v);
}

float LengthSquared(const Vec4& v) {
    return glm::dot(v, v);
}

float Length(const Vec2& v) {
    return glm::length(v);
}

float Length(const Vec3& v) {
    return glm::length(v);
}

float Length(const Vec4& v) {
    return glm::length(v);
}

Vec2 Normalize(const Vec2& v) {
    const float lenSq = LengthSquared(v);
    if (lenSq <= kEpsilon * kEpsilon) {
        return Vec2(0.0f);
    }
    return v / std::sqrt(lenSq);
}

Vec3 Normalize(const Vec3& v) {
    const float lenSq = LengthSquared(v);
    if (lenSq <= kEpsilon * kEpsilon) {
        return Vec3(0.0f);
    }
    return v / std::sqrt(lenSq);
}

Vec4 Normalize(const Vec4& v) {
    const float lenSq = LengthSquared(v);
    if (lenSq <= kEpsilon * kEpsilon) {
        return Vec4(0.0f);
    }
    return v / std::sqrt(lenSq);
}

float Distance(const Vec2& a, const Vec2& b) {
    return glm::distance(a, b);
}

float Distance(const Vec3& a, const Vec3& b) {
    return glm::distance(a, b);
}

float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

Vec2 Lerp(const Vec2& a, const Vec2& b, float t) {
    return glm::mix(a, b, t);
}

Vec3 Lerp(const Vec3& a, const Vec3& b, float t) {
    return glm::mix(a, b, t);
}

Vec4 Lerp(const Vec4& a, const Vec4& b, float t) {
    return glm::mix(a, b, t);
}

Mat3 IdentityMat3() {
    return Mat3(1.0f);
}

Mat4 IdentityMat4() {
    return Mat4(1.0f);
}

Mat4 Translate(const Mat4& m, const Vec3& offset) {
    return glm::translate(m, offset);
}

Mat4 Rotate(const Mat4& m, float angleRadians, const Vec3& axis) {
    return glm::rotate(m, angleRadians, Normalize(axis));
}

Mat4 Scale(const Mat4& m, const Vec3& scale) {
    return glm::scale(m, scale);
}

Mat4 LookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
    return glm::lookAt(eye, target, up);
}

Mat4 Perspective(float fovYRadians, float aspect, float nearZ, float farZ) {
    return glm::perspective(fovYRadians, aspect, nearZ, farZ);
}

Mat4 Orthographic(float left, float right, float bottom, float top, float nearZ, float farZ) {
    return glm::ortho(left, right, bottom, top, nearZ, farZ);
}

Quat QuatFromAxisAngle(const Vec3& axis, float angleRadians) {
    return glm::angleAxis(angleRadians, Normalize(axis));
}

Quat QuatFromEulerRadians(const Vec3& eulerRadians) {
    return Quat(eulerRadians);
}

Quat Slerp(const Quat& a, const Quat& b, float t) {
    return glm::slerp(a, b, t);
}

Mat4 ToMat4(const Quat& q) {
    return glm::mat4_cast(q);
}

Mat3 NormalMatrix(const Mat4& model) {
    return glm::transpose(glm::inverse(Mat3(model)));
}

const float* ValuePtr(const Mat4& m) {
    return glm::value_ptr(m);
}

const float* ValuePtr(const Mat3& m) {
    return glm::value_ptr(m);
}

bool NearlyEqual(float a, float b, float epsilon) {
    return std::fabs(a - b) <= epsilon;
}

bool NearlyEqual(const Vec2& a, const Vec2& b, float epsilon) {
    return NearlyEqual(a.x, b.x, epsilon) && NearlyEqual(a.y, b.y, epsilon);
}

bool NearlyEqual(const Vec3& a, const Vec3& b, float epsilon) {
    return NearlyEqual(a.x, b.x, epsilon) &&
           NearlyEqual(a.y, b.y, epsilon) &&
           NearlyEqual(a.z, b.z, epsilon);
}

bool NearlyEqual(const Vec4& a, const Vec4& b, float epsilon) {
    return NearlyEqual(a.x, b.x, epsilon) &&
           NearlyEqual(a.y, b.y, epsilon) &&
           NearlyEqual(a.z, b.z, epsilon) &&
           NearlyEqual(a.w, b.w, epsilon);
}

bool NearlyEqual(const Mat4& a, const Mat4& b, float epsilon) {
    for (int col = 0; col < 4; ++col) {
        if (!NearlyEqual(a[col], b[col], epsilon)) {
            return false;
        }
    }
    return true;
}

bool NearlyEqual(const Quat& a, const Quat& b, float epsilon) {
    const bool direct = NearlyEqual(a.x, b.x, epsilon) &&
                        NearlyEqual(a.y, b.y, epsilon) &&
                        NearlyEqual(a.z, b.z, epsilon) &&
                        NearlyEqual(a.w, b.w, epsilon);
    const bool negated = NearlyEqual(a.x, -b.x, epsilon) &&
                         NearlyEqual(a.y, -b.y, epsilon) &&
                         NearlyEqual(a.z, -b.z, epsilon) &&
                         NearlyEqual(a.w, -b.w, epsilon);
    return direct || negated;
}

}  // namespace frameflow::math
