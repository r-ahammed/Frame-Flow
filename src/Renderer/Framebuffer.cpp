#include "Renderer/Framebuffer.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#include <string>

namespace frameflow::renderer {

Framebuffer::~Framebuffer() {
    Shutdown();
}

bool Framebuffer::Create(int width, int height, bool hdr) {
    Shutdown();

    if (width <= 0 || height <= 0) {
        return false;
    }

    width_ = width;
    height_ = height;
    hdr_ = hdr;
    depthOnly_ = false;

    glGenFramebuffers(1, &fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

    glGenTextures(1, &colorAttachment_);
    glBindTexture(GL_TEXTURE_2D, colorAttachment_);
    const GLint internalFmt = hdr ? GL_RGBA16F : GL_RGBA8;
    const GLenum pixelType = hdr ? GL_FLOAT : GL_UNSIGNED_BYTE;
    glTexImage2D(GL_TEXTURE_2D, 0, internalFmt, width_, height_, 0, GL_RGBA, pixelType, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorAttachment_, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &depthAttachment_);
    glBindRenderbuffer(GL_RENDERBUFFER, depthAttachment_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width_, height_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depthAttachment_);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    if (status != GL_FRAMEBUFFER_COMPLETE) {
        core::LogError("Renderer", "Framebuffer incomplete (status " + std::to_string(status) + ").");
        Shutdown();
        return false;
    }

    return true;
}

bool Framebuffer::CreateDepthOnly(int width, int height) {
    Shutdown();

    if (width <= 0 || height <= 0) {
        return false;
    }

    width_ = width;
    height_ = height;
    hdr_ = false;
    depthOnly_ = true;

    glGenFramebuffers(1, &fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

    glGenTextures(1, &depthAttachment_);
    glBindTexture(GL_TEXTURE_2D, depthAttachment_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width_, height_, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    constexpr float kBorderWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, kBorderWhite);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthAttachment_, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindTexture(GL_TEXTURE_2D, 0);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    if (status != GL_FRAMEBUFFER_COMPLETE) {
        core::LogError("Renderer", "Depth-only Framebuffer incomplete (status " + std::to_string(status) + ").");
        Shutdown();
        return false;
    }

    return true;
}

bool Framebuffer::Resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        return false;
    }
    if (width == width_ && height == height_ && IsValid()) {
        return true;
    }
    return depthOnly_ ? CreateDepthOnly(width, height) : Create(width, height, hdr_);
}

void Framebuffer::Shutdown() {
    if (depthAttachment_ != 0) {
        if (depthOnly_) {
            glDeleteTextures(1, &depthAttachment_);
        } else {
            glDeleteRenderbuffers(1, &depthAttachment_);
        }
        depthAttachment_ = 0;
    }
    if (colorAttachment_ != 0) {
        glDeleteTextures(1, &colorAttachment_);
        colorAttachment_ = 0;
    }
    if (fbo_ != 0) {
        glDeleteFramebuffers(1, &fbo_);
        fbo_ = 0;
    }
    width_ = 0;
    height_ = 0;
    hdr_ = false;
    depthOnly_ = false;
}

void Framebuffer::Bind() const {
    if (fbo_ != 0) {
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_);
        glViewport(0, 0, width_, height_);
    }
}

void Framebuffer::Unbind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

bool Framebuffer::ReadRgbaPixels(std::vector<uint8_t>& outRgba) const {
    if (!IsValid() || depthOnly_ || width_ <= 0 || height_ <= 0) {
        return false;
    }
    const size_t required = static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u;
    if (outRgba.size() != required) {
        outRgba.resize(required);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width_, height_, GL_RGBA, GL_UNSIGNED_BYTE, outRgba.data());
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return true;
}

}  // namespace frameflow::renderer
