#include "input.h"
#include "screen.h"
#include "observer.h"

void Input::accept()
{
    if (key_press(GLFW_KEY_W) && key_press(GLFW_KEY_S))
    {
        Observer::input.z = 0;
    }
    else
    {
        Observer::input.z = key_press(GLFW_KEY_W) ? -1 : key_press(GLFW_KEY_S) ? 1 : 0;
    }

    if (key_press(GLFW_KEY_A) && key_press(GLFW_KEY_D))
    {
        Observer::input.x = 0;
    }
    else
    {
        Observer::input.x = key_press(GLFW_KEY_A) ? -1 : key_press(GLFW_KEY_D) ? 1 : 0;
    }

    if (key_press(GLFW_KEY_Q) && key_press(GLFW_KEY_E))
    {
        Observer::input.y = 0;
    }
    else
    {
        Observer::input.y = key_press(GLFW_KEY_Q) ? -1 : key_press(GLFW_KEY_E) ? 1 : 0;
    }

    // only allow looking around when the cursor is disabled
    if (glfwGetInputMode(Screen::window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED)
    {
        mouse_look();
    }
}

bool Input::key_press(int key)
{
    return glfwGetKey(Screen::window, key) == GLFW_PRESS;
}

bool Input::key_release(int key)
{
    return glfwGetKey(Screen::window, key) == GLFW_RELEASE;
}

void Input::key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    // enable and disable the cursor
    if (key == GLFW_KEY_H && action == GLFW_PRESS)
    {
        if (cursor_enabled)
        {
            Observer::view.initial = true;

            glfwSetInputMode(Screen::window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else
        {
            glfwSetInputMode(Screen::window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }

        cursor_enabled = !cursor_enabled;

        glfwSetCursorPos(Screen::window, WIDTH / 2, HEIGHT / 2);
    }

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(Screen::window, true);
    }
}

void Input::mouse_look()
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
