#include "Renderer/Texture2D.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

#include <algorithm>
#include <vector>

namespace frameflow::renderer {

namespace {

GLint ToGlWrap(TextureWrap wrap) {
    return (wrap == TextureWrap::ClampToEdge) ? GL_CLAMP_TO_EDGE : GL_REPEAT;
}

GLint ToGlMinFilter(TextureFilter filter, bool mipmaps) {
    if (!mipmaps) {
        return (filter == TextureFilter::Nearest) ? GL_NEAREST : GL_LINEAR;
    }
    return (filter == TextureFilter::Nearest) ? GL_NEAREST_MIPMAP_NEAREST : GL_LINEAR_MIPMAP_LINEAR;
}

GLint ToGlMagFilter(TextureFilter filter) {
    return (filter == TextureFilter::Nearest) ? GL_NEAREST : GL_LINEAR;
}

}  // namespace

Texture2D::~Texture2D() {
    Shutdown();
}

Texture2D::Texture2D(Texture2D&& other) noexcept
    : textureId_(other.textureId_),
      width_(other.width_),
      height_(other.height_) {
    other.textureId_ = 0;
    other.width_ = 0;
    other.height_ = 0;
}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
    if (this != &other) {
        Shutdown();
        textureId_ = other.textureId_;
        width_ = other.width_;
        height_ = other.height_;
        other.textureId_ = 0;
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

bool Texture2D::LoadFromFile(const std::string& filePath, const TextureParams& params) {
    stbi_set_flip_vertically_on_load(params.flipVertically ? 1 : 0);

    int width = 0;
    int height = 0;
    int channels = 0;
    stbi_uc* pixels = stbi_load(filePath.c_str(), &width, &height, &channels, STBI_rgb_alpha);
    if (pixels == nullptr) {
        core::LogError("Renderer", "Failed to load texture '" + filePath + "': " +
                                       (stbi_failure_reason() ? stbi_failure_reason() : "unknown"));
        return false;
    }

    const bool ok = CreateFromRgbaData(pixels, width, height, params);
    stbi_image_free(pixels);
    return ok;
}

bool Texture2D::CreateFromRgbaData(const uint8_t* pixels, int width, int height, const TextureParams& params) {
    Shutdown();

    if (pixels == nullptr || width <= 0 || height <= 0) {
        core::LogError("Renderer", "Texture2D::CreateFromRgbaData called with invalid arguments.");
        return false;
    }

    glGenTextures(1, &textureId_);
    glBindTexture(GL_TEXTURE_2D, textureId_);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, ToGlWrap(params.wrapS));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, ToGlWrap(params.wrapT));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, ToGlMinFilter(params.minFilter, params.generateMipmaps));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ToGlMagFilter(params.magFilter));

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixels
    );

    if (params.generateMipmaps) {
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    width_ = width;
    height_ = height;
    return true;
}

void Texture2D::Shutdown() {
    if (textureId_ != 0) {
        glDeleteTextures(1, &textureId_);
        textureId_ = 0;
    }
    width_ = 0;
    height_ = 0;
}

void Texture2D::Bind(uint32_t slot) const {
    if (textureId_ != 0) {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, textureId_);
    }
}

void Texture2D::Unbind(uint32_t slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture2D Texture2D::CreateSolidWhite() {
    constexpr uint8_t kWhite[4] = {255, 255, 255, 255};
    TextureParams params{};
    params.minFilter = TextureFilter::Nearest;
    params.magFilter = TextureFilter::Nearest;
    params.generateMipmaps = false;

    Texture2D tex;
    tex.CreateFromRgbaData(kWhite, 1, 1, params);
    return tex;
}

Texture2D Texture2D::CreateCheckerboard(int size, int checkSize) {
    const int s = std::max(2, size);
    const int c = std::max(1, checkSize);
    std::vector<uint8_t> pixels(static_cast<size_t>(s * s * 4), 255);

    for (int y = 0; y < s; ++y) {
        for (int x = 0; x < s; ++x) {
            const bool dark = (((x / c) + (y / c)) % 2) == 0;
            const uint8_t v = dark ? 190 : 245;
            const size_t idx = static_cast<size_t>((y * s + x) * 4);
            pixels[idx + 0] = v;
            pixels[idx + 1] = v;
            pixels[idx + 2] = v;
            pixels[idx + 3] = 255;
        }
    }

    TextureParams params{};
    params.minFilter = TextureFilter::Nearest;
    params.magFilter = TextureFilter::Nearest;
    params.generateMipmaps = true;

    Texture2D tex;
    tex.CreateFromRgbaData(pixels.data(), s, s, params);
    return tex;
}

Texture2D Texture2D::CreateDefaultNormalMap() {
    constexpr uint8_t kFlatNormal[4] = {128, 128, 255, 255};
    TextureParams params{};
    params.minFilter = TextureFilter::Nearest;
    params.magFilter = TextureFilter::Nearest;
    params.generateMipmaps = false;

    Texture2D tex;
    tex.CreateFromRgbaData(kFlatNormal, 1, 1, params);
    return tex;
}

}  // namespace frameflow::renderer
