#pragma once

#include <string>

struct GLFWwindow;

namespace engine {

    class Window {
    public:
        Window(int width, int height, std::string title);
        ~Window();

        bool shouldClose() const;
        void pollEvents() const;
        void swapBuffers() const;

        GLFWwindow* handle() const;
        int width() const;
        int height() const;

    private:
        static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

    private:
        GLFWwindow* m_window = nullptr;
        int m_width = 0;
        int m_height = 0;
        std::string m_title;
    };

} // namespace engine
