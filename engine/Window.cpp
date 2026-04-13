#include "engine/Window.h"
#include "engine/Core.h"
#include "engine/Input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace engine {

    Window::Window(int width, int height, std::string title)
        : m_width(width), m_height(height), m_title(std::move(title)) {
        check(glfwInit(), "Failed to initialize GLFW");

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        m_window = glfwCreateWindow(m_width, m_height, m_title.c_str(), nullptr, nullptr);
        check(m_window != nullptr, "Failed to create GLFW window");

        glfwMakeContextCurrent(m_window);
        glfwSwapInterval(1);

        check(gladLoadGLLoader((GLADloadproc)glfwGetProcAddress), "Failed to initialize GLAD");

        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
        glViewport(0, 0, m_width, m_height);

        Input::initialize(m_window);
    }

    Window::~Window() {
        if (m_window) {
            glfwDestroyWindow(m_window);
        }
        glfwTerminate();
    }

    bool Window::shouldClose() const {
        return glfwWindowShouldClose(m_window);
    }

    void Window::pollEvents() const {
        glfwPollEvents();
    }

    void Window::swapBuffers() const {
        glfwSwapBuffers(m_window);
    }

    GLFWwindow* Window::handle() const {
        return m_window;
    }

    int Window::width() const {
        return m_width;
    }

    int Window::height() const {
        return m_height;
    }

    void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        if (self) {
            self->m_width = width;
            self->m_height = height;
        }
        glViewport(0, 0, width, height);
    }

} // namespace engine