#include "Renderer/Shader.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#include <string>
#include <vector>

namespace frameflow::renderer {

Shader::~Shader() {
    Shutdown();
}

Shader::Shader(Shader&& other) noexcept
    : programId_(other.programId_) {
    other.programId_ = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        Shutdown();
        programId_ = other.programId_;
        other.programId_ = 0;
    }
    return *this;
}

bool Shader::CompileFromSource(std::string_view vertexSource, std::string_view fragmentSource) {
    Shutdown();

    const unsigned int vertexShader = CompileStage(GL_VERTEX_SHADER, vertexSource);
    if (vertexShader == 0) {
        return false;
    }

    const unsigned int fragmentShader = CompileStage(GL_FRAGMENT_SHADER, fragmentSource);
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return false;
    }

    const unsigned int program = glCreateProgram();
    if (program == 0) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        core::LogError("Renderer", "Failed to create OpenGL shader program.");
        return false;
    }

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    // Shader stages are no longer needed once linked into the program.
    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int linkStatus = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
    if (linkStatus != GL_TRUE) {
        int logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> infoLog(static_cast<size_t>(logLength > 0 ? logLength : 1), '\0');
        if (logLength > 0) {
            glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());
        }
        core::LogError("Renderer", std::string("Shader link failed:\n") + infoLog.data());
        glDeleteProgram(program);
        return false;
    }

    programId_ = program;
    return true;
}

void Shader::Shutdown() {
    if (programId_ != 0) {
        glDeleteProgram(programId_);
        programId_ = 0;
    }
}

void Shader::Bind() const {
    if (programId_ != 0) {
        glUseProgram(programId_);
    }
}

void Shader::Unbind() const {
    glUseProgram(0);
}

void Shader::SetInt(const char* name, int value) const {
    if (programId_ != 0) {
        glUniform1i(glGetUniformLocation(programId_, name), value);
    }
}

void Shader::SetFloat(const char* name, float value) const {
    if (programId_ != 0) {
        glUniform1f(glGetUniformLocation(programId_, name), value);
    }
}

void Shader::SetVec3(const char* name, float x, float y, float z) const {
    if (programId_ != 0) {
        glUniform3f(glGetUniformLocation(programId_, name), x, y, z);
    }
}

void Shader::SetVec4(const char* name, float x, float y, float z, float w) const {
    if (programId_ != 0) {
        glUniform4f(glGetUniformLocation(programId_, name), x, y, z, w);
    }
}

void Shader::SetMat3(const char* name, const float* columnMajor9) const {
    if (programId_ != 0 && columnMajor9 != nullptr) {
        glUniformMatrix3fv(glGetUniformLocation(programId_, name), 1, GL_FALSE, columnMajor9);
    }
}

void Shader::SetMat4(const char* name, const float* columnMajor16) const {
    if (programId_ != 0 && columnMajor16 != nullptr) {
        glUniformMatrix4fv(glGetUniformLocation(programId_, name), 1, GL_FALSE, columnMajor16);
    }
}

unsigned int Shader::CompileStage(unsigned int type, std::string_view source) {
    const unsigned int shader = glCreateShader(type);
    if (shader == 0) {
        core::LogError("Renderer", "Failed to create OpenGL shader stage.");
        return 0;
    }

    const char* srcPtr = source.data();
    const int srcLen = static_cast<int>(source.size());
    glShaderSource(shader, 1, &srcPtr, &srcLen);
    glCompileShader(shader);

    int compileStatus = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);
    if (compileStatus != GL_TRUE) {
        int logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> infoLog(static_cast<size_t>(logLength > 0 ? logLength : 1), '\0');
        if (logLength > 0) {
            glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());
        }
        core::LogError("Renderer", std::string("Shader compilation failed:\n") + infoLog.data());
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

}  // namespace frameflow::renderer
