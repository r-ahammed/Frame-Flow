#include "Animation/Skeleton.hpp"
#include "Renderer/Frustum.hpp"

#include <iostream>
#include <vector>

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
    using namespace frameflow::animation;
    using namespace frameflow::math;
    using namespace frameflow::renderer;

    // 1. Frustum Culling tests
    const Mat4 proj = Perspective(Radians(60.0f), 16.0f / 9.0f, 0.1f, 50.0f);
    const Mat4 view = LookAt(Vec3(0.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    Frustum frustum;
    frustum.ExtractFromViewProjection(proj * view);

    Expect(frustum.IntersectsSphere(Vec3(0.0f, 0.0f, 0.0f), 1.0f), "Origin sphere is inside frustum");
    Expect(!frustum.IntersectsSphere(Vec3(0.0f, 0.0f, 20.0f), 1.0f), "Sphere behind camera is culled");
    Expect(!frustum.IntersectsSphere(Vec3(100.0f, 0.0f, 0.0f), 1.0f), "Far off-screen sphere is culled");

    // 2. Attachment Socket & Look-At Rigging tests
    Skeleton skel;
    const Mat4 handBind = Translate(IdentityMat4(), Vec3(1.0f, 2.0f, 0.0f));
    const int handIdx = skel.AddBone("RightHand", -1, handBind, glm::inverse(handBind));

    std::vector<Mat4> globals;
    std::vector<Mat4> skinning;
    skel.ComputeBonePalette({}, globals, skinning);

    AttachmentSocket swordSocket{"SwordSocket", handIdx, Vec3(0.0f, 0.5f, 0.0f), Vec3(0.0f)};
    const Mat4 swordWorld = Skeleton::ComputeSocketWorldMatrix(swordSocket, globals);
    const Vec4 swordPos = swordWorld * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(swordPos, Vec4(1.0f, 2.5f, 0.0f, 1.0f), 1e-4f),
           "AttachmentSocket computes world offset from bone transform");

    const Mat4 lookRot = Skeleton::ComputeLookAtBoneRotation(Vec3(0.0f), Vec3(5.0f, 0.0f, 0.0f));
    const Vec4 lookFwd = lookRot * Vec4(0.0f, 0.0f, -1.0f, 0.0f);
    Expect(NearlyEqual(Vec3(lookFwd), Vec3(1.0f, 0.0f, 0.0f), 1e-4f),
           "LookAt constraint aims -Z forward toward +X target");

    if (gFailures > 0) {
        std::cerr << "[RiggingAndFrustumTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[RiggingAndFrustumTests] All frustum & rigging assertions passed.\n";
    return 0;
}
