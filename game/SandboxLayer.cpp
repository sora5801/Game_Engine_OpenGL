#include "game/SandboxLayer.h"

#include "engine/Input.h"
#include "engine/Mesh.h"
#include "engine/Shader.h"
#include "engine/Time.h"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

SandboxLayer::SandboxLayer(engine::Application& app)
    : m_app(app) {
}

void SandboxLayer::onAttach() {
    m_shader = std::make_unique<engine::Shader>(
        "assets/shaders/basic.vert",
        "assets/shaders/basic.frag"
    );

    m_mesh = std::make_shared<engine::Mesh>(cubeVertices(), cubeIndices());

    engine::Entity cube;
    cube.mesh = m_mesh;
    cube.transform.position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_scene.entities.push_back(cube);
}

void SandboxLayer::onUpdate() {
    float dt = engine::Time::deltaTime();
    float speed = 3.0f;

    if (engine::Input::keyDown(GLFW_KEY_W)) {
        m_scene.camera.position += m_scene.camera.forward * speed * dt;
    }
    if (engine::Input::keyDown(GLFW_KEY_S)) {
        m_scene.camera.position -= m_scene.camera.forward * speed * dt;
    }

    if (!m_scene.entities.empty()) {
        m_scene.entities[0].transform.rotation.y += dt;
        m_scene.entities[0].transform.rotation.x += dt * 0.5f;
    }
}

void SandboxLayer::onRender() {
    m_app.renderer().beginFrame(0.08f, 0.09f, 0.12f, 1.0f);
    m_app.renderer().drawScene(m_scene, *m_shader, m_app.window().width(), m_app.window().height());
}

std::vector<engine::Vertex> SandboxLayer::cubeVertices() {
    return {
        {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 1.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.3f, 0.3f, 0.3f}}
    };
}

std::vector<unsigned int> SandboxLayer::cubeIndices() {
    return {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        0, 1, 5, 5, 4, 0,
        2, 3, 7, 7, 6, 2,
        0, 3, 7, 7, 4, 0,
        1, 2, 6, 6, 5, 1
    };
}