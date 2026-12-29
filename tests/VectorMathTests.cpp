#include "Core/Math.hpp"

#include <cmath>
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

    // 1. Vec2 / Vec3 / Vec4 arithmetic
    const Vec2 a2(3.0f, 4.0f);
    const Vec2 b2(1.0f, -2.0f);
    Expect(NearlyEqual(a2 + b2, Vec2(4.0f, 2.0f)), "Vec2 addition");
    Expect(NearlyEqual(a2 - b2, Vec2(2.0f, 6.0f)), "Vec2 subtraction");
    Expect(NearlyEqual(a2 * 2.0f, Vec2(6.0f, 8.0f)), "Vec2 scalar multiply");

    const Vec3 a3(1.0f, 2.0f, 3.0f);
    const Vec3 b3(4.0f, -5.0f, 6.0f);
    Expect(NearlyEqual(a3 + b3, Vec3(5.0f, -3.0f, 9.0f)), "Vec3 addition");

    const Vec4 a4(1.0f, 2.0f, 3.0f, 4.0f);
    const Vec4 b4(2.0f, 0.0f, -1.0f, 0.5f);
    Expect(NearlyEqual(Dot(a4, b4), 1.0f), "Vec4 dot product");

    // 2. Dot & Cross products
    Expect(NearlyEqual(Dot(Vec2(1.0f, 0.0f), Vec2(0.0f, 1.0f)), 0.0f), "Vec2 orthogonal dot");
    Expect(NearlyEqual(Dot(a3, b3), 12.0f), "Vec3 dot product");

    const Vec3 xAxis(1.0f, 0.0f, 0.0f);
    const Vec3 yAxis(0.0f, 1.0f, 0.0f);
    const Vec3 zAxis(0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(Cross(xAxis, yAxis), zAxis), "Cross(X, Y) == Z");
    Expect(NearlyEqual(Cross(yAxis, xAxis), -zAxis), "Cross(Y, X) == -Z");

    // 3. Length & Normalize (including zero-vector safety)
    Expect(NearlyEqual(Length(a2), 5.0f), "Vec2 3-4-5 length");
    Expect(NearlyEqual(LengthSquared(a2), 25.0f), "Vec2 length squared");

    const Vec3 n3 = Normalize(Vec3(0.0f, 3.0f, 4.0f));
    Expect(NearlyEqual(Length(n3), 1.0f), "Vec3 normalized length == 1");
    Expect(NearlyEqual(n3, Vec3(0.0f, 0.6f, 0.8f)), "Vec3 normalized components");

    const Vec3 zeroNorm = Normalize(Vec3(0.0f, 0.0f, 0.0f));
    Expect(!std::isnan(zeroNorm.x) && !std::isnan(zeroNorm.y) && !std::isnan(zeroNorm.z),
           "Zero vector Normalize produces no NaN");
    Expect(NearlyEqual(zeroNorm, Vec3(0.0f)), "Zero vector Normalize returns zero");

    const Vec2 zeroNorm2 = Normalize(Vec2(0.0f));
    Expect(NearlyEqual(zeroNorm2, Vec2(0.0f)), "Zero Vec2 Normalize returns zero");

    const Vec4 zeroNorm4 = Normalize(Vec4(0.0f));
    Expect(NearlyEqual(zeroNorm4, Vec4(0.0f)), "Zero Vec4 Normalize returns zero");

    // 4. Distance & Lerp
    Expect(NearlyEqual(Distance(Vec3(1.0f, 2.0f, 3.0f), Vec3(1.0f, 5.0f, 7.0f)), 5.0f),
           "Vec3 distance");
    Expect(NearlyEqual(Lerp(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 20.0f, 30.0f), 0.25f),
                       Vec3(2.5f, 5.0f, 7.5f)),
           "Vec3 lerp");

    if (gFailures > 0) {
        std::cerr << "[VectorMathTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[VectorMathTests] All vector math assertions passed.\n";
    return 0;
}
