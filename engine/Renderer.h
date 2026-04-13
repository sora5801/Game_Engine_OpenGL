#pragma once

namespace engine {

    class Scene;
    class Shader;

    class Renderer {
    public:
        Renderer();
        void beginFrame(float r, float g, float b, float a);
        void drawScene(const Scene& scene, const Shader& shader, int width, int height);
    };

} // namespace engine
