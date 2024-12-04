#pragma once

#include "def.h"

class Input
{
public:
    static void accept();

    [[nodiscard]] static bool key_press(int key);
    [[nodiscard]] static bool key_release(int key);

    static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);

private:
    static inline bool cursor_enabled;

    static void mouse_look();
};
