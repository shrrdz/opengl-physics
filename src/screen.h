#pragma once

#ifndef __SCREEN_H__
#define __SCREEN_H__

#include "def.h"

class Screen
{
public:
    static inline GLFWwindow *window;

    static void initialize(std::size_t width, std::size_t height);

    static void clear();
    static void swap();

    [[nodiscard]] static std::size_t width();
    [[nodiscard]] static std::size_t height();

    [[nodiscard]] static float aspect_ratio();

    [[nodiscard]] static gla::vec2 cursor_position();

private:
    [[nodiscard]] static std::pair<int, int> dimensions();
};

#endif // __SCREEN_H__
