#pragma once

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

namespace engine {

    class Shader {
    public:
        Shader(const std::string& vertexPath, const std::string& fragmentPath);
        ~Shader();

        void bind() const;
        void setMat4(const std::string& name, const glm::mat4& value) const;

    private:
        unsigned int compile(unsigned int type, const char* source);
        int uniformLocation(const std::string& name) const;
        static std::string readFile(const std::string& path);

    private:
        unsigned int m_program = 0;
        mutable std::unordered_map<std::string, int> m_cache;
    };

} // namespace engine
