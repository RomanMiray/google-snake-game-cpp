#pragma once

#include <SDL3/SDL.h>
#include <random>
#include <deque>

class AppContext;
class SDL_Texture;
class Context;

class Food
{
public:
    Food(AppContext& context, int cell_size, SDL_FPoint cell_count);
    ~Food();

    void render(float upper_panel_gap, float outer_bound_gap);

    void generate_random_position(const std::deque<SDL_FPoint>& snake_body);

    void set_position(float x, float y) {position.x = x; position.y = y; }
    SDL_FPoint get_position() const { return position; }

private:

    int cell_size;
    SDL_FPoint cell_count;

    AppContext& context;
    SDL_Texture* texture; 
    SDL_FPoint position{0.0f, 0.0f};

    std::mt19937 rng{std::random_device{}()};
};