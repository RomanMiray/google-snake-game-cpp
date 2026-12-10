#pragma once

class Renderer;
class Window;
class InputManager;

struct AppContext
{
    Renderer* renderer = nullptr;
    Window* window = nullptr;
    InputManager* input_manager = nullptr;
};