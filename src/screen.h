#pragma once

#include "def.h"
#include "input.h"

class Screen
{
public:
    static inline GLFWwindow *window;

    static void initialize();

    static void clear();
    static void swap();

    [[nodiscard]] static gla::vec2 cursor_position();
};
