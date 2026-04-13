#pragma once

#include "engine/Transform.h"
#include <memory>

namespace engine {

    class Mesh;

    struct Entity {
        Transform transform;
        std::shared_ptr<Mesh> mesh;
    };

} // namespace engine
