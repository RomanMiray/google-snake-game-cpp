#include "input_manager.h"
#include "app/app_context.h"
#include "core/renderer.h"

void InputManager::begin_frame()
{
    keys_just_pressed.clear();
    keys_just_released.clear();
    mouse_buttons_just_pressed.clear();
    mouse_buttons_just_released.clear();
    mouse_moved_this_frame = false;
}

void InputManager::handle_event(const SDL_Event& event)
{
    switch (event.type)
    {
        case SDL_EVENT_KEY_DOWN:
            keys_down.insert(event.key.scancode);
            keys_just_pressed.insert(event.key.scancode);
            break;
        
        case SDL_EVENT_KEY_UP:
            keys_down.erase(event.key.scancode);
            keys_just_released.insert(event.key.scancode);
            break;
        
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            mouse_buttons_down.insert(event.button.button);
            mouse_buttons_just_pressed.insert(event.button.button);
            break;

        case SDL_EVENT_MOUSE_BUTTON_UP:
            mouse_buttons_down.erase(event.button.button);
            mouse_buttons_just_released.insert(event.button.button);
            break;

        case SDL_EVENT_MOUSE_MOTION:
        {
            mouse_x = event.motion.x;
            mouse_y = event.motion.y;

            mouse_moved_this_frame = true;
            break;
        }
    }
}

bool InputManager::is_key_down(SDL_Scancode key) const
{
    return keys_down.count(key) != 0;
}

bool InputManager::is_key_just_pressed(SDL_Scancode key) const
{
    return keys_just_pressed.count(key) != 0;
}

bool InputManager::is_key_just_released(SDL_Scancode key) const
{
    return keys_just_released.count(key) != 0;
}

bool InputManager::is_mouse_button_down(Uint8 button) const
{
    return mouse_buttons_down.count(button) != 0;
}

bool InputManager::is_mouse_button_just_pressed(Uint8 button) const
{
    return mouse_buttons_just_pressed.count(button) != 0;
}

bool InputManager::is_mouse_button_just_released(Uint8 button) const
{
    return mouse_buttons_just_released.count(button) != 0;
}