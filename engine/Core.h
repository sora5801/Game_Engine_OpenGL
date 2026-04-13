#pragma once

#include <memory>
#include <stdexcept>
#include <string>

namespace engine {

    inline void check(bool condition, const std::string& message) {
        if (!condition) {
            throw std::runtime_error(message);
        }
    }

} // namespace engine
