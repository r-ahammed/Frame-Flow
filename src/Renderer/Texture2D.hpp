#pragma once

#include <cstdint>
#include <string>

namespace frameflow::renderer {

enum class TextureFilter {
    Nearest,
    Linear
};

enum class TextureWrap {
    Repeat,
    ClampToEdge
};

struct TextureParams {
    TextureFilter minFilter = TextureFilter::Linear;
    TextureFilter magFilter = TextureFilter::Linear;
    TextureWrap wrapS = TextureWrap::Repeat;
    TextureWrap wrapT = TextureWrap::Repeat;
    bool generateMipmaps = true;
    bool flipVertically = true;
};

/**
 * @brief RAII 2D OpenGL texture with mipmap and sampler configuration.
 */
class Texture2D {
public:
    Texture2D() = default;
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    bool LoadFromFile(const std::string& filePath, const TextureParams& params = {});
    bool CreateFromRgbaData(const uint8_t* pixels, int width, int height, const TextureParams& params = {});
    void Shutdown();

    void Bind(uint32_t slot = 0) const;
    void Unbind(uint32_t slot = 0) const;

    bool IsValid() const { return textureId_ != 0; }
    unsigned int GetId() const { return textureId_; }
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

    static Texture2D CreateSolidWhite();
    static Texture2D CreateCheckerboard(int size = 64, int checkSize = 8);
    static Texture2D CreateDefaultNormalMap();

private:
    unsigned int textureId_ = 0;
    int width_ = 0;
    int height_ = 0;
};

}  // namespace frameflow::renderer
