#pragma once

#include "def.h"

class Input
{
public:
    static void accept();

    static bool key_press(int key);
    static bool key_release(int key);

    static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);

private:
    static void mouse_look();
};
