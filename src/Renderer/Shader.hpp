#pragma once

#include <string_view>

namespace frameflow::renderer {

/**
 * @brief RAII wrapper for an OpenGL shader program.
 */
class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    bool CompileFromSource(std::string_view vertexSource, std::string_view fragmentSource);
    void Shutdown();

    void Bind() const;
    void Unbind() const;

    void SetInt(const char* name, int value) const;
    void SetFloat(const char* name, float value) const;
    void SetVec3(const char* name, float x, float y, float z) const;
    void SetVec4(const char* name, float x, float y, float z, float w) const;
    void SetMat3(const char* name, const float* columnMajor9) const;
    void SetMat4(const char* name, const float* columnMajor16) const;

    bool IsValid() const { return programId_ != 0; }
    unsigned int GetId() const { return programId_; }

private:
    static unsigned int CompileStage(unsigned int type, std::string_view source);

    unsigned int programId_ = 0;
};

}  // namespace frameflow::renderer
