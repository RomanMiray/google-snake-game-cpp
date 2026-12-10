#pragma once

#include <string>

class SDL_Window;

class Window
{
public:
    Window(const std::string& title, const int width, const int height);
    ~Window();

    SDL_Window* get() const { return window; }

    int get_width() const { return width; }
    int get_height() const { return height; }

private:
    const int width;
    const int height;
    SDL_Window* window = nullptr;
};