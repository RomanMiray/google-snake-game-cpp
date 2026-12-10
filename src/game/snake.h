#pragma once

#include <SDL3/SDL.h>

#include <deque>

class AppContext;

class Snake
{
public:
    Snake(AppContext& context, int cell_size, SDL_FPoint cell_count, std::deque<SDL_FPoint> body);
    std::deque<SDL_FPoint> body = {};
    SDL_FPoint direction = {1, 0};
    bool add_segment = false;

    bool check_collision_with_food(SDL_FPoint food_position);
    bool check_collision_with_edges();
    bool check_collision_with_tail();

    void render(float upper_panel_gap, float outer_bound_gap);
    void update(double delta_time);
    void handle_event();

    void reset();

private:
    void set_direction(SDL_FPoint new_direction);

    std::deque<SDL_FPoint> previous_body;
    std::deque<SDL_FPoint> direction_queue;

    int cell_size;
    SDL_FPoint cell_count;

    double move_accumulator = 0.0;
    static constexpr double seconds_per_move = 0.10;

    AppContext& context;
};