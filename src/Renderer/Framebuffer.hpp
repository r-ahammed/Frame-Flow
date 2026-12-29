#pragma once

#include <cstdint>
#include <vector>

namespace frameflow::renderer {

/**
 * @brief RAII OpenGL Framebuffer supporting LDR (RGBA8), HDR (RGBA16F), and Depth-Only shadow maps.
 */
class Framebuffer {
public:
    Framebuffer() = default;
    ~Framebuffer();

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;
    Framebuffer(Framebuffer&&) = delete;
    Framebuffer& operator=(Framebuffer&&) = delete;

    bool Create(int width, int height, bool hdr = false);
    bool CreateDepthOnly(int width, int height);
    bool Resize(int width, int height);
    void Shutdown();

    void Bind() const;
    void Unbind() const;
    bool ReadRgbaPixels(std::vector<uint8_t>& outRgba) const;

    unsigned int GetColorAttachmentId() const { return colorAttachment_; }
    unsigned int GetDepthAttachmentId() const { return depthAttachment_; }
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
    bool IsHdr() const { return hdr_; }
    bool IsDepthOnly() const { return depthOnly_; }
    bool IsValid() const { return fbo_ != 0 && (depthOnly_ ? depthAttachment_ != 0 : colorAttachment_ != 0); }

private:
    unsigned int fbo_ = 0;
    unsigned int colorAttachment_ = 0;
    unsigned int depthAttachment_ = 0;
    int width_ = 0;
    int height_ = 0;
    bool hdr_ = false;
    bool depthOnly_ = false;
};

}  // namespace frameflow::renderer
