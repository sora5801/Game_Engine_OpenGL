#include "engine/Renderer.h"
#include "engine/Scene.h"
#include "engine/Shader.h"
#include "engine/Mesh.h"

#include <glad/glad.h>

namespace engine {

    Renderer::Renderer() {
        glEnable(GL_DEPTH_TEST);
    }

    void Renderer::beginFrame(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::drawScene(const Scene& scene, const Shader& shader, int width, int height) {
        float aspect = height == 0 ? 1.0f : static_cast<float>(width) / static_cast<float>(height);

        shader.bind();
        shader.setMat4("uView", scene.camera.view());
        shader.setMat4("uProjection", scene.camera.projection(aspect));

        for (const auto& entity : scene.entities) {
            shader.setMat4("uModel", entity.transform.matrix());
            entity.mesh->draw();
        }
    }

} // namespace engine