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
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(Screen::window, true);
    }
}
