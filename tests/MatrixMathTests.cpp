#include "Core/Math.hpp"

#include <iostream>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::math;

    // 1. Angle conversions
    Expect(NearlyEqual(Radians(180.0f), kPi, 1e-5f), "Radians(180) == Pi");
    Expect(NearlyEqual(Degrees(kPi), 180.0f, 1e-4f), "Degrees(Pi) == 180");

    // 2. TRS transformations
    const Mat4 t = Translate(IdentityMat4(), Vec3(2.0f, 3.0f, -4.0f));
    const Vec4 pT = t * Vec4(1.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(pT, Vec4(3.0f, 3.0f, -4.0f, 1.0f), 1e-5f), "Translate point");

    const Mat4 r = Rotate(IdentityMat4(), Radians(90.0f), Vec3(0.0f, 0.0f, 1.0f));
    const Vec4 pR = r * Vec4(1.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(pR, Vec4(0.0f, 1.0f, 0.0f, 1.0f), 1e-5f), "Rotate X 90 deg around Z -> Y");

    const Mat4 s = Scale(IdentityMat4(), Vec3(2.0f, 3.0f, 4.0f));
    const Vec4 pS = s * Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    Expect(NearlyEqual(pS, Vec4(2.0f, 3.0f, 4.0f, 1.0f), 1e-5f), "Scale point");

    // 3. LookAt & Perspective & Orthographic
    const Mat4 view = LookAt(Vec3(0.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    const Vec4 originInView = view * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(originInView, Vec4(0.0f, 0.0f, -5.0f, 1.0f), 1e-5f), "LookAt transforms origin to -5 Z");

    const Mat4 proj = Perspective(Radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f);
    const Vec4 clipPoint = proj * Vec4(0.0f, 0.0f, -5.0f, 1.0f);
    Expect(clipPoint.w > 0.0f, "Perspective positive clip W for in-front point");

    const Mat4 ortho = Orthographic(-10.0f, 10.0f, -10.0f, 10.0f, -1.0f, 1.0f);
    const Vec4 orthoPoint = ortho * Vec4(10.0f, -10.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(orthoPoint, Vec4(1.0f, -1.0f, 0.0f, 1.0f), 1e-5f), "Orthographic corner mapping");

    // 4. Quaternions & Slerp
    const Quat q90 = QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), Radians(90.0f));
    const Vec4 rotatedByQuat = ToMat4(q90) * Vec4(0.0f, 0.0f, 1.0f, 1.0f);
    Expect(NearlyEqual(rotatedByQuat, Vec4(1.0f, 0.0f, 0.0f, 1.0f), 1e-5f), "Quat 90 deg around Y maps +Z to +X");

    const Quat q0 = QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), 0.0f);
    const Quat qMid = Slerp(q0, q90, 0.5f);
    const Quat q45 = QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), Radians(45.0f));
    Expect(NearlyEqual(qMid, q45, 1e-5f), "Slerp halfway matches 45 deg quat");

    // 5. NormalMatrix & ValuePtr
    const Mat3 nMat = NormalMatrix(IdentityMat4());
    Expect(NearlyEqual(nMat[0], Vec3(1.0f, 0.0f, 0.0f), 1e-5f), "NormalMatrix of identity");
    Expect(ValuePtr(t)[12] == 2.0f && ValuePtr(t)[13] == 3.0f && ValuePtr(t)[14] == -4.0f,
           "ValuePtr column-major translation layout");

    if (gFailures > 0) {
        std::cerr << "[MatrixMathTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[MatrixMathTests] All matrix & quaternion assertions passed.\n";
    return 0;
}
