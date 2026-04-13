#pragma once

#include "engine/Camera.h"
#include "engine/Entity.h"
#include <vector>

namespace engine {

    class Scene {
    public:
        Camera camera;
        std::vector<Entity> entities;
    };

} // namespace engine