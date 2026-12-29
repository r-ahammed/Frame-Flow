#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace frameflow::math {

using Vec2 = glm::vec2;
using Vec3 = glm::vec3;
using Vec4 = glm::vec4;

using IVec2 = glm::ivec2;
using IVec3 = glm::ivec3;
using IVec4 = glm::ivec4;

using Mat3 = glm::mat3;
using Mat4 = glm::mat4;
using Quat = glm::quat;

inline constexpr float kEpsilon = 1e-6f;
inline constexpr float kPi = 3.14159265358979323846f;

// Angle conversions
float Radians(float degrees);
float Degrees(float radians);

// Vector operations
float Dot(const Vec2& a, const Vec2& b);
float Dot(const Vec3& a, const Vec3& b);
float Dot(const Vec4& a, const Vec4& b);

Vec3 Cross(const Vec3& a, const Vec3& b);

float LengthSquared(const Vec2& v);
float LengthSquared(const Vec3& v);
float LengthSquared(const Vec4& v);

float Length(const Vec2& v);
float Length(const Vec3& v);
float Length(const Vec4& v);

/**
 * @brief Returns a unit-length vector, or zero vector if input length is below epsilon.
 */
Vec2 Normalize(const Vec2& v);
Vec3 Normalize(const Vec3& v);
Vec4 Normalize(const Vec4& v);

float Distance(const Vec2& a, const Vec2& b);
float Distance(const Vec3& a, const Vec3& b);

float Lerp(float a, float b, float t);
Vec2 Lerp(const Vec2& a, const Vec2& b, float t);
Vec3 Lerp(const Vec3& a, const Vec3& b, float t);
Vec4 Lerp(const Vec4& a, const Vec4& b, float t);

// Matrix & Quaternion operations
Mat3 IdentityMat3();
Mat4 IdentityMat4();

Mat4 Translate(const Mat4& m, const Vec3& offset);
Mat4 Rotate(const Mat4& m, float angleRadians, const Vec3& axis);
Mat4 Scale(const Mat4& m, const Vec3& scale);

Mat4 LookAt(const Vec3& eye, const Vec3& target, const Vec3& up);
Mat4 Perspective(float fovYRadians, float aspect, float nearZ, float farZ);
Mat4 Orthographic(float left, float right, float bottom, float top, float nearZ, float farZ);

Quat QuatFromAxisAngle(const Vec3& axis, float angleRadians);
Quat QuatFromEulerRadians(const Vec3& eulerRadians);
Quat Slerp(const Quat& a, const Quat& b, float t);
Mat4 ToMat4(const Quat& q);

Mat3 NormalMatrix(const Mat4& model);
const float* ValuePtr(const Mat4& m);
const float* ValuePtr(const Mat3& m);

// Approximate comparisons
bool NearlyEqual(float a, float b, float epsilon = kEpsilon);
bool NearlyEqual(const Vec2& a, const Vec2& b, float epsilon = kEpsilon);
bool NearlyEqual(const Vec3& a, const Vec3& b, float epsilon = kEpsilon);
bool NearlyEqual(const Vec4& a, const Vec4& b, float epsilon = kEpsilon);
bool NearlyEqual(const Mat4& a, const Mat4& b, float epsilon = kEpsilon);
bool NearlyEqual(const Quat& a, const Quat& b, float epsilon = kEpsilon);

}  // namespace frameflow::math
