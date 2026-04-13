#pragma once

#include <glm/glm.hpp>
#include <vector>

namespace engine {

    struct Vertex {
        glm::vec3 position;
        glm::vec3 color;
    };

    class Mesh {
    public:
        Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        ~Mesh();

        void draw() const;

    private:
        unsigned int m_vao = 0;
        unsigned int m_vbo = 0;
        unsigned int m_ebo = 0;
        int m_indexCount = 0;
    };

} // namespace engine
