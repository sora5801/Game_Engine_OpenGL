#pragma once

#include "engine/Application.h"
#include "engine/Scene.h"
#include "engine/Mesh.h"
#include <memory>

namespace engine {
    class Shader;
    class Mesh;
}

class SandboxLayer : public engine::Layer {
public:
    explicit SandboxLayer(engine::Application& app);

    void onAttach() override;
    void onUpdate() override;
    void onRender() override;

private:
    static std::vector<engine::Vertex> cubeVertices();
    static std::vector<unsigned int> cubeIndices();

private:
    engine::Application& m_app;
    engine::Scene m_scene;
    std::unique_ptr<engine::Shader> m_shader;
    std::shared_ptr<engine::Mesh> m_mesh;
};
