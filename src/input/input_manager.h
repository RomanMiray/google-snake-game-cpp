#pragma once

#include <SDL3/SDL.h>
#include <unordered_set>

class AppContext;

class InputManager
{
public:
    void begin_frame(); 
    void handle_event(const SDL_Event& event);

    bool is_key_down(SDL_Scancode key) const;

    // one time event
    bool is_key_just_pressed(SDL_Scancode key) const;
    bool is_key_just_released(SDL_Scancode key) const;

    bool is_mouse_button_down(Uint8 button) const;
    bool is_mouse_button_just_pressed(Uint8 button) const;
    bool is_mouse_button_just_released(Uint8 button) const;

    bool is_mouse_moving() const { return mouse_moved_this_frame; }

    float get_mouse_x() const { return mouse_x; }
    float get_mouse_y() const { return mouse_y; }

private:
    std::unordered_set<SDL_Scancode> keys_down;
    std::unordered_set<SDL_Scancode> keys_just_pressed;
    std::unordered_set<SDL_Scancode> keys_just_released;

    std::unordered_set<Uint8> mouse_buttons_down;
    std::unordered_set<Uint8> mouse_buttons_just_pressed;
    std::unordered_set<Uint8> mouse_buttons_just_released;

    float mouse_x = 0.0f;
    float mouse_y = 0.0f;

    bool mouse_moved_this_frame = false;
};