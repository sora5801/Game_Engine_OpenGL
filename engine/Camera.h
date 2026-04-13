#pragma once

#include <glm/glm.hpp>

namespace engine {

    class Camera {
    public:
        glm::vec3 position{ 0.0f, 0.0f, 5.0f };
        glm::vec3 forward{ 0.0f, 0.0f, -1.0f };
        glm::vec3 up{ 0.0f, 1.0f, 0.0f };
        float fov = 60.0f;
        float nearClip = 0.1f;
        float farClip = 100.0f;

        glm::mat4 view() const;
        glm::mat4 projection(float aspect) const;
    };

} // namespace engine
