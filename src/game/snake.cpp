#include "game/snake.h"

#include "app/app_context.h"
#include "core/renderer.h"
#include "input/input_manager.h"

#include <SDL3/SDL.h>

Snake::Snake(AppContext& context, int cell_size, SDL_FPoint cell_count, std::deque<SDL_FPoint> body)
  : context(context), cell_size(cell_size), cell_count(cell_count), body(body)
{
    previous_body = body;
}

void Snake::set_direction(SDL_FPoint new_direction)
{
    SDL_FPoint last_direction = direction;

    if (!direction_queue.empty())
        last_direction = direction_queue.back();

    if (new_direction.x == -last_direction.x &&
        new_direction.y == -last_direction.y)
        return;

    if (new_direction.x == last_direction.x &&
        new_direction.y == last_direction.y)
        return;

    if (direction_queue.size() >= 2)
        return;

    direction_queue.push_back(new_direction);
}

bool Snake::check_collision_with_food(SDL_FPoint food_position)
{
    const SDL_FPoint head = body.front();

    if (head.x == food_position.x && head.y == food_position.y)
    {
        return true;
    }

    return false;
}

bool Snake::check_collision_with_edges()
{
    if (body[0].x == cell_count.x || body[0].x == -1)
    {
        return true;
    }

    if (body[0].y == cell_count.y || body[0].y == -1)
    {
        return true;
    }

    return false;
}

bool Snake::check_collision_with_tail()
{
    std::deque<SDL_FPoint> headless_body = body;
    headless_body.pop_front();

    for (const auto segment : headless_body)
    {
        if (segment.x == body[0].x && segment.y == body[0].y)
        {
            return true;
        }
    }

    return false;
}

void Snake::reset()
{
    body.clear();
    previous_body.clear();

    body.push_back({4, 8});
    body.push_back({3, 8});
    body.push_back({2, 8});

    previous_body = body;
    set_direction({1, 0});

    move_accumulator = 0.0;
    add_segment = false;
}

void Snake::render(float upper_panel_gap, float outer_bound_gap)
{
    float movement = static_cast<float>(move_accumulator / seconds_per_move);

    for (size_t i = 0; i < body.size(); i++)
    {
        float x = previous_body[i].x + (body[i].x - previous_body[i].x) * movement;
        float y = previous_body[i].y + (body[i].y - previous_body[i].y) * movement;

        SDL_FRect rect = {
            x * cell_size + outer_bound_gap,
            y * cell_size + upper_panel_gap + outer_bound_gap,
            static_cast<float>(cell_size),
            static_cast<float>(cell_size)
        };

        context.renderer->render_rectangle(&rect, 255, 255, 255, 255);
    }
}

void Snake::update(double delta_time)
{
    move_accumulator += delta_time;

    while (move_accumulator >= seconds_per_move)
    {
        previous_body = body;

        if (!direction_queue.empty())
        {
            direction = direction_queue.front();
            direction_queue.pop_front();
        }

        SDL_FPoint new_head = {
            body.front().x + direction.x,
            body.front().y + direction.y
        };

        if (!add_segment)
        {
            body.pop_back();
        }
        else
        {
            add_segment = false;
        }

        body.push_front(new_head);

        if (previous_body.size() < body.size())
        {
            previous_body.push_back(body.back());
        }

        move_accumulator -= seconds_per_move;
    }
}

void Snake::handle_event()
{
    if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_W) ||
        context.input_manager->is_key_just_pressed(SDL_SCANCODE_UP))
        set_direction({0, -1});

    if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_S) ||
        context.input_manager->is_key_just_pressed(SDL_SCANCODE_DOWN))
        set_direction({0, 1});

    if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_A) ||
        context.input_manager->is_key_just_pressed(SDL_SCANCODE_LEFT))
        set_direction({-1, 0});

    if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_D) ||
        context.input_manager->is_key_just_pressed(SDL_SCANCODE_RIGHT))
        set_direction({1, 0});
}