#pragma once

#include <gl/glew.h>
#include <glfw/glfw3.h>

class Screen
{
public:
    static inline GLFWwindow *window;

    static void initialize();

    static void clear();
    static void swap();
};
