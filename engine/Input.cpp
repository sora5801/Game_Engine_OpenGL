#include "engine/Input.h"
#include <GLFW/glfw3.h>

namespace engine {

    GLFWwindow* Input::s_window = nullptr;

    void Input::initialize(GLFWwindow* window) {
        s_window = window;
    }

    bool Input::keyDown(int key) {
        return glfwGetKey(s_window, key) == GLFW_PRESS;
    }

    bool Input::mouseDown(int button) {
        return glfwGetMouseButton(s_window, button) == GLFW_PRESS;
    }

} // namespace engine