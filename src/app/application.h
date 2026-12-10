#pragma once

#include "app/app_context.h"

#include <memory>

class Window;
class Renderer;
class Game;

class Application
{
public:
    Application();
    ~Application();

    int run();

private:
    void process_events();
    void update(double delta_time);
    void render();

    bool running = false;

    std::unique_ptr<Window> window;
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<InputManager> input_manager;
    std::unique_ptr<Game> game;

    AppContext context;
};