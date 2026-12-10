#include "core/renderer.h"
#include "app/app_context.h"
#include "core/window.h"

Renderer::Renderer(AppContext& context)
{
    renderer = SDL_CreateRenderer(context.window->get(), nullptr);
    if (!renderer) throw std::runtime_error(std::string("Failed to initialize Renderer: ") + SDL_GetError());

    set_blend_mode(SDL_BLENDMODE_BLEND);
}

Renderer::~Renderer()
{
    SDL_DestroyRenderer(renderer);
    renderer = nullptr;
}

void Renderer::clear(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderClear(renderer);
}

void Renderer::present()
{
    SDL_RenderPresent(renderer);
}

void Renderer::set_blend_mode(SDL_BlendMode blend_mode)
{
    SDL_SetRenderDrawBlendMode(renderer, blend_mode);
}

void Renderer::render_texture(SDL_Texture* texture, const SDL_FRect* src_rect, const SDL_FRect* dst_rect)
{
    SDL_RenderTexture(renderer, texture, src_rect, dst_rect);
}

void Renderer::render_rectangle(const SDL_FRect* rect, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a)
{   
    set_render_draw_color(r, g, b, a);
    SDL_RenderFillRect(renderer, rect);
    set_render_draw_color(0, 0, 0, 0);
}

void Renderer::render_rectangle(const SDL_FRect* rect, SDL_Color color)
{   
    set_render_draw_color(color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, rect);
    set_render_draw_color(0, 0, 0, 0);
}

void Renderer::set_render_draw_color(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}