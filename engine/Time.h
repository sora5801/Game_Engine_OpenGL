#pragma once

namespace engine {

    class Time {
    public:
        static float deltaTime() { return s_deltaTime; }
        static float elapsed() { return s_elapsed; }

        static void update(float dt) {
            s_deltaTime = dt;
            s_elapsed += dt;
        }

    private:
        inline static float s_deltaTime = 0.0f;
        inline static float s_elapsed = 0.0f;
    };

} // namespace engine
