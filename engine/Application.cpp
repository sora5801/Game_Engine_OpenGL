#include "engine/Application.h"
#include "engine/Core.h"
#include "engine/Input.h"
#include "engine/Time.h"

#include <GLFW/glfw3.h>
#include <chrono>

namespace engine {

    Application::Application(int width, int height, const std::string& title)
        : m_window(width, height, title) {
    }

    void Application::setLayer(std::unique_ptr<Layer> layer) {
        m_layer = std::move(layer);
    }

    Window& Application::window() {
        return m_window;
    }

    Renderer& Application::renderer() {
        return m_renderer;
    }

    void Application::run() {
        check(m_layer != nullptr, "Application layer not set");
        m_layer->onAttach();

        using clock = std::chrono::high_resolution_clock;
        auto previous = clock::now();

        while (!m_window.shouldClose()) {
            auto current = clock::now();
            std::chrono::duration<float> dt = current - previous;
            previous = current;
            Time::update(dt.count());

            m_window.pollEvents();

            if (Input::keyDown(GLFW_KEY_ESCAPE)) {
                glfwSetWindowShouldClose(m_window.handle(), true);
            }

            m_layer->onUpdate();
            m_layer->onRender();

            m_window.swapBuffers();
        }

        m_layer->onDetach();
    }

}