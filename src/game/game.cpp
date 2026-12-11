#include "game/game.h"

#include "app/app_context.h"
#include "game/grid.h"
#include "game/food.h"
#include "game/snake.h"
#include "core/colors.h"
#include "core/renderer.h"
#include "core/window.h"
#include "input/input_manager.h"

#include <SDL3_image/SDL_image.h>
#include <deque>
#include <fstream>

Game::~Game() = default;

Game::Game(AppContext& context)
  : context(context)
{

    load_best_score();

    game_over_image = IMG_LoadTexture(context.renderer->get(), "assets/game_over_image.png");
    apple_score_texture = IMG_LoadTexture(context.renderer->get(), "assets/food_texture.png");

    grid = std::make_unique<Grid>(context);
    grid->set_cell_size(35);
    grid->set_cell_count({17, 15});

    snake = std::make_unique<Snake>(context, grid->get_cell_size(), grid->get_cell_count(), std::deque<SDL_FPoint>{{4, 7}, {3, 7}, {2, 7}});

    food = std::make_unique<Food>(context, grid->get_cell_size(), grid->get_cell_count());
    food->set_position(13, 7);
}

bool Game::finish_game()
{
    if (snake->check_collision_with_edges() || snake->check_collision_with_tail()) return true;

    return false;
}

void Game::start_game()
{
    snake->reset();
    food->set_position(13, 8);

    score = 0;

    game_over = false;
    waiting_for_input = true;
}

void Game::load_best_score()
{
    std::fstream file("highscore.txt");

    if (file.is_open())
    {
        file >> best_score;
        file.close();
    }
}

void Game::save_best_score()
{
    std::ofstream file("highscore.txt");

    if (file.is_open())
    {
        file << best_score;
        file.close();
    }
}

void Game::render()
{
    SDL_FRect grid_background = {0.0f, upper_panel_gap, static_cast<float>(context.window->get_width()), static_cast<float>(context.window->get_height())};
    context.renderer->render_rectangle(&grid_background, Colors::grid_background);

    grid->render(upper_panel_gap, outer_bound_gap);
    food->render(upper_panel_gap, outer_bound_gap);
    snake->render(upper_panel_gap, outer_bound_gap);

    SDL_FRect upper_panel = {0.0f, 0.0f, static_cast<float>(context.window->get_width()), upper_panel_gap};
    context.renderer->render_rectangle(&upper_panel, Colors::upper_menu_green);

    const float apple_score_size = static_cast<float>(grid->get_cell_size()) + 3.0f;
    SDL_FRect apple_score = {20.0f, upper_panel_gap / 2.0f - apple_score_size / 2.0f,
                            apple_score_size, apple_score_size};
    context.renderer->render_texture(apple_score_texture, nullptr, &apple_score);

    if (game_over)
    {
        render_game_over();
    }
}

void Game::render_game_over()
{
    SDL_FRect dark_back_rect = {0.0f, 0.0f, 
        static_cast<float>(context.window->get_width()), 
        static_cast<float>(context.window->get_height())};
    context.renderer->render_rectangle(&dark_back_rect, Colors::transparent_black);

    float menu_w = 300.0f;
    float menu_h = 365.0f;
    float menu_x = context.window->get_width() / 2.0f - menu_w / 2.0f;
    float menu_y = 100.0f;
    SDL_FRect menu_rect = {menu_x, menu_y, menu_w, menu_h};
    context.renderer->render_texture(game_over_image, 0, &menu_rect);
}

void Game::update(double delta_time)
{
    if (game_over || waiting_for_input) return;

    snake->update(delta_time);

    if (finish_game())
    {
        game_over = true;
        return;
    }

    if (snake->check_collision_with_food(food->get_position()))
    {
        score += 1;

        if (score >= best_score)
        {
            best_score = score;
            save_best_score();
        }

        food->generate_random_position(snake->body);
        snake->add_segment = true;
    }

    food->update(delta_time);
}

void Game::process_events()
{

    if (game_over)
    {
        if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_RETURN) || 
            context.input_manager->is_key_just_pressed(SDL_SCANCODE_SPACE))
        {
            start_game();
        }
        return;
    }

    if (waiting_for_input)
    {
        if (context.input_manager->is_key_just_pressed(SDL_SCANCODE_W) ||
            context.input_manager->is_key_just_pressed(SDL_SCANCODE_S) ||
            context.input_manager->is_key_just_pressed(SDL_SCANCODE_D))
        {
            waiting_for_input = false;
            snake->handle_event();
        } 
        
        return;
    }

    snake->handle_event();
}