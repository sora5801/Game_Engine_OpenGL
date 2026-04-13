#include "engine/Camera.h"
#include <glm/gtc/matrix_transform.hpp>

namespace engine {

    glm::mat4 Camera::view() const {
        return glm::lookAt(position, position + forward, up);
    }

    glm::mat4 Camera::projection(float aspect) const {
        return glm::perspective(glm::radians(fov), aspect, nearClip, farClip);
    }

} // namespace engine