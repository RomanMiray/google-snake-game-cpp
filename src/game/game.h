#pragma once

class AppContext;
class Grid;
class Food;
class Snake;
class SDL_Texture;

#include <memory>

class Game
{
public:
    Game(AppContext& context);
    ~Game();

    void render();
    void update(double delta_time);
    void process_events();

    bool finish_game();
    void start_game();

private:

    void render_game_over();

    float upper_panel_gap = 70.0f;
    float outer_bound_gap = 30.0f;

    bool game_over = true;
    bool waiting_for_input = true;

    std::unique_ptr<Grid> grid;
    std::unique_ptr<Food> food;
    std::unique_ptr<Snake> snake;

    SDL_Texture* game_over_image;

    AppContext& context;
};