#include "core/window.h"

#include <stdexcept>
#include <SDL3/SDL.h>

Window::Window(const std::string& title, const int width, const int height)
  : width(width), height(height)
{
    window = SDL_CreateWindow(title.c_str(), width, height, 0);
}

Window::~Window()
{
    SDL_DestroyWindow(window);
}