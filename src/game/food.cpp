#include "game/food.h"

#include "app/app_context.h"
#include "core/renderer.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <stdexcept>
#include <string>
#include <cmath>

Food::Food(AppContext& context, int cell_size, SDL_FPoint cell_count)
  : context(context), cell_size(cell_size), cell_count(cell_count)
{
    texture = IMG_LoadTexture(context.renderer->get(), "assets/food_texture.png");
    if (!texture)
        throw std::runtime_error(std::string("Failed to load food texture:") + SDL_GetError());
}

Food::~Food()
{
    SDL_DestroyTexture(texture);
}

void Food::generate_random_position(const std::deque<SDL_FPoint>& snake_body)
{
    std::uniform_int_distribution<int> x(0, cell_count.x - 1);
    std::uniform_int_distribution<int> y(0, cell_count.y - 1);

    bool on_snake;

    do
    {
        on_snake = false;

        set_position(
            static_cast<float>(x(rng)),
            static_cast<float>(y(rng))
        );

        for (const auto& segment : snake_body)
        {
            if (segment.x == position.x && segment.y == position.y)
            {
                on_snake = true;
                break;
            }
        }

    } while (on_snake);
}

void Food::update(double delta_time)
{
    animation_time += static_cast<float>(delta_time);
}

void Food::render(float upper_panel_gap, float outer_bound_gap)
{
    float pulse = (std::sin(animation_time * animation_speed) + 1.0f) / 2.0f;
    float scale = min_scale + (max_scale - min_scale) * pulse;
    float food_size = (static_cast<float>(cell_size) + 15.0f) * scale;
    float food_offset = (static_cast<float>(cell_size) - food_size) / 2.0f;
    const float lift = 3.0f;

    const SDL_FRect dst_rect = {
        position.x * cell_size + outer_bound_gap + food_offset,
        position.y * cell_size + upper_panel_gap + outer_bound_gap + food_offset - lift,
        food_size,
        food_size
    };

    context.renderer->render_texture(texture, nullptr, &dst_rect);
}