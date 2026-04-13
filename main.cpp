#include "engine/Application.h"
#include "game/SandboxLayer.h"

#include <iostream>

int main() {
    try {
        engine::Application app(1280, 720, "OpenGL Engine");
        app.setLayer(std::make_unique<SandboxLayer>(app));
        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}