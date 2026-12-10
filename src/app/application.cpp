#include "app/application.h"

#include "core/renderer.h"
#include "input/input_manager.h"
#include "core/window.h"
#include "game/game.h"

#include <SDL3/SDL.h>

#include <stdexcept>
#include <string>

// TODO Sound and Music only!

namespace AppConfig
{
    constexpr int window_width = 650;
    constexpr int window_height = 650;

    [[maybe_unused]] constexpr auto title = "Snake Game";
    [[maybe_unused]] constexpr auto version = "1.0";
};

Application::~Application() = default;

Application::Application()
{
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_EVENTS))
        throw std::runtime_error(std::string("SDL_Initialization failed: ") + SDL_GetError());

    window = std::make_unique<Window>(AppConfig::title, AppConfig::window_width, AppConfig::window_height);
    context.window = window.get();

    renderer = std::make_unique<Renderer>(context);
    context.renderer = renderer.get();

    input_manager = std::make_unique<InputManager>();
    context.input_manager = input_manager.get();

    game = std::make_unique<Game>(context);

    running = true;
}

int Application::run()
{
    // delta time logics
    Uint64 previous_ticks = SDL_GetTicks();

    while (running)
    {
        const Uint64 current_ticks = SDL_GetTicks();
        const double delta_time = static_cast<double>(current_ticks - previous_ticks) / 1000.0f;
        previous_ticks = current_ticks;

        process_events();
        update(delta_time);
        render();
    }

    return 0;
}

void Application::process_events()
{
    input_manager->begin_frame();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
            running = false;
        
        input_manager->handle_event(event);
        game->process_events();
    }
}

void Application::update(double delta_time)
{
    game->update(delta_time);
}

void Application::render()
{
    renderer->clear(0, 0, 0, 0);

    game->render();

    renderer->present();
}