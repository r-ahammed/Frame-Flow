#include "Renderer/Material.hpp"

namespace frameflow::renderer {

void Material::Bind(const Texture2D& fallbackWhiteTexture, const Texture2D* fallbackNormalTexture) const {
    if (shader == nullptr || !shader->IsValid()) {
        return;
    }

    shader->Bind();
    shader->SetVec3("uMaterial.baseColor", baseColor.x, baseColor.y, baseColor.z);
    shader->SetVec3("uMaterial.shadowTint", shadowTint.x, shadowTint.y, shadowTint.z);
    shader->SetFloat("uMaterial.specularStrength", specularStrength);
    shader->SetFloat("uMaterial.shininess", shininess);
    shader->SetFloat("uMaterial.metallic", metallic);
    shader->SetFloat("uMaterial.roughness", roughness);
    shader->SetFloat("uMaterial.rimStrength", rimStrength);
    shader->SetFloat("uMaterial.celSpecThreshold", celSpecThreshold);
    shader->SetInt("uMaterial.useVertexColor", useVertexColor ? 1 : 0);

    if (diffuseTexture != nullptr && diffuseTexture->IsValid()) {
        diffuseTexture->Bind(0);
    } else {
        fallbackWhiteTexture.Bind(0);
    }
    shader->SetInt("uDiffuseMap", 0);

    if (normalTexture != nullptr && normalTexture->IsValid()) {
        normalTexture->Bind(2);
        shader->SetInt("uNormalMap", 2);
        shader->SetInt("uHasNormalMap", 1);
    } else if (fallbackNormalTexture != nullptr && fallbackNormalTexture->IsValid()) {
        fallbackNormalTexture->Bind(2);
        shader->SetInt("uNormalMap", 2);
        shader->SetInt("uHasNormalMap", 0);
    } else {
        shader->SetInt("uHasNormalMap", 0);
    }
}

}  // namespace frameflow::renderer
