#include "game/grid.h"

#include "core/colors.h"
#include "core/renderer.h"
#include "app/app_context.h"

Grid::Grid(AppContext& context)
  : context(context)
{
}

void Grid::render(float upper_panel, float outer_bounder)
{
    bool num_color = 1;
    for (int i = outer_bounder; i < cell_count.x * cell_size + outer_bounder; i+=cell_size)
    {
        for (int j = upper_panel + outer_bounder; j < cell_count.y * cell_size + upper_panel + outer_bounder; j+=cell_size)
        {
            SDL_FRect rect = {
                static_cast<float>(i), 
                static_cast<float>(j), 
                static_cast<float>(cell_size), 
                static_cast<float>(cell_size)
            };
            if (num_color == 1) 
            {
                context.renderer->render_rectangle(&rect, Colors::grid_light);
                num_color = 0;
            }
            else if (num_color == 0)
            {
                context.renderer->render_rectangle(&rect, Colors::grid_dark);
                num_color = 1;
            }
        }
    }
}