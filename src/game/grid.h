#pragma once

#include <SDL3/SDL.h>

class AppContext;

class Grid
{
public:
    Grid(AppContext& context);
    void set_cell_size(int cell_size) { this->cell_size = cell_size; }
    void set_cell_count(SDL_FPoint cell_count) { this->cell_count = cell_count; }

    int get_cell_size() const { return cell_size; }
    SDL_FPoint get_cell_count() const { return cell_count; }

    void render(float upper_panel, float grid_bounder);

private:
    int cell_size = 0;
    SDL_FPoint cell_count = {0, 0};

    AppContext& context;
};