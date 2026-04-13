#pragma once

#include "engine/Renderer.h"
#include "engine/Window.h"
#include <memory>

namespace engine {

    class Layer {
    public:
        virtual ~Layer() = default;
        virtual void onAttach() {}
        virtual void onUpdate() {}
        virtual void onRender() {}
        virtual void onDetach() {}
    };

    class Application {
    public:
        Application(int width, int height, const std::string& title);

        void setLayer(std::unique_ptr<Layer> layer);
        void run();

        Window& window();
        Renderer& renderer();

    private:
        Window m_window;
        Renderer m_renderer;
        std::unique_ptr<Layer> m_layer;
    };

} // namespace engine
