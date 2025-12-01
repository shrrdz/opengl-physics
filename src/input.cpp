#include "input.h"
#include "screen.h"
#include "observer.h"

void Input::accept() noexcept
{
    // only allow looking around when the cursor is disabled
    if (!cursor_enabled())
    {
        mouse_look();
    }

    // observer :: forward | backward
    Observer::input.z = key_hold(GLFW_KEY_W) && key_hold(GLFW_KEY_S) ? 0.0F : key_hold(GLFW_KEY_W) ? -1.0F : key_hold(GLFW_KEY_S) ? 1.0F : 0.0F;

    // observer :: left | right
    Observer::input.x = key_hold(GLFW_KEY_A) && key_hold(GLFW_KEY_D) ? 0.0F : key_hold(GLFW_KEY_A) ? -1.0F : key_hold(GLFW_KEY_D) ? 1.0F : 0.0F;

    // observer :: down | up
    Observer::input.y = key_hold(GLFW_KEY_Q) && key_hold(GLFW_KEY_E) ? 0.0F : key_hold(GLFW_KEY_Q) ? -1.0F : key_hold(GLFW_KEY_E) ? 1.0F : 0.0F;

    // enable and disable the cursor
    if (key_press(GLFW_KEY_H))
    {
        if (cursor_enabled())
        {
            Observer::view.initial = true;

            glfwSetInputMode(Screen::window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else
        {
            glfwSetInputMode(Screen::window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }

        glfwSetCursorPos(Screen::window, Screen::width() >> 1, Screen::height() >> 1);
    }

    if (key_press(GLFW_KEY_ESCAPE))
    {
        glfwSetWindowShouldClose(Screen::window, true);
    }
}

bool Input::key_hold(int key) noexcept
{
    return glfwGetKey(Screen::window, key) == GLFW_PRESS;
}

bool Input::key_press(int key) noexcept
{
    const bool current_key_state = key_hold(key);
    const bool pressed_last = previous_key_states[key];

    previous_key_states[key] = current_key_state;

    const bool pressed = current_key_state && !pressed_last;

    return pressed;
}

bool Input::key_release(int key) noexcept
{
    return glfwGetKey(Screen::window, key) == GLFW_RELEASE;
}

bool Input::cursor_enabled() noexcept
{
    return glfwGetInputMode(Screen::window, GLFW_CURSOR) != GLFW_CURSOR_DISABLED;
}

void Input::mouse_look() noexcept
{
    if (Observer::view.initial)
    {
        Observer::view.last = Screen::cursor_position();

        Observer::view.initial = false;
    }

    const float offset_x = Screen::cursor_position().x - Observer::view.last.x;
    const float offset_y = Observer::view.last.y - Screen::cursor_position().y;

    Observer::view.last = Screen::cursor_position();

    Observer::view.look(gla::radians(offset_y), gla::radians(offset_x));
}
