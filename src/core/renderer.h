#pragma once

#include <cstdint>
#include <SDL3/SDL.h>

class AppContext;

class Window;

class Renderer
{
public:
    Renderer(AppContext& context);
    ~Renderer();

    void clear(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a);
    void present();

    void set_blend_mode(SDL_BlendMode blend_mode);

    void render_texture(SDL_Texture* texture, const SDL_FRect* src_rect, const SDL_FRect* dst_rect);
    void render_rectangle(const SDL_FRect* rect, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a);
    void render_rectangle(const SDL_FRect* rect, SDL_Color color);

    SDL_Renderer* get() const { return renderer; }

private:
    void set_render_draw_color(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a);

    SDL_Renderer* renderer = nullptr;
};