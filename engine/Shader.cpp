#include "engine/Shader.h"
#include "engine/Core.h"

#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace engine {

    std::string Shader::readFile(const std::string& path) {
        std::ifstream in(path);
        check(in.is_open(), "Failed to open shader file: " + path);
        std::stringstream buffer;
        buffer << in.rdbuf();
        return buffer.str();
    }

    Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
        std::string vertexSrc = readFile(vertexPath);
        std::string fragmentSrc = readFile(fragmentPath);

        unsigned int vs = compile(GL_VERTEX_SHADER, vertexSrc.c_str());
        unsigned int fs = compile(GL_FRAGMENT_SHADER, fragmentSrc.c_str());

        m_program = glCreateProgram();
        glAttachShader(m_program, vs);
        glAttachShader(m_program, fs);
        glLinkProgram(m_program);

        int success = 0;
        glGetProgramiv(m_program, GL_LINK_STATUS, &success);
        if (!success) {
            char info[1024]{};
            glGetProgramInfoLog(m_program, sizeof(info), nullptr, info);
            throw std::runtime_error(std::string("Program link failed: ") + info);
        }

        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    Shader::~Shader() {
        if (m_program) {
            glDeleteProgram(m_program);
        }
    }

    void Shader::bind() const {
        glUseProgram(m_program);
    }

    void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
        glUniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }

    unsigned int Shader::compile(unsigned int type, const char* source) {
        unsigned int shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char info[1024]{};
            glGetShaderInfoLog(shader, sizeof(info), nullptr, info);
            throw std::runtime_error(std::string("Shader compile failed: ") + info);
        }

        return shader;
    }

    int Shader::uniformLocation(const std::string& name) const {
        auto it = m_cache.find(name);
        if (it != m_cache.end()) {
            return it->second;
        }

        int location = glGetUniformLocation(m_program, name.c_str());
        m_cache[name] = location;
        return location;
    }

} // namespace engine