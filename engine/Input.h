#pragma once

struct GLFWwindow;

namespace engine {

    class Input {
    public:
        static void initialize(GLFWwindow* window);
        static bool keyDown(int key);
        static bool mouseDown(int button);

    private:
        static GLFWwindow* s_window;
    };

} // namespace engine
