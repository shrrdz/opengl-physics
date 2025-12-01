#pragma once

#ifndef __SCREEN_H__
#define __SCREEN_H__

#include "def.h"

class Screen
{
public:
    static inline GLFWwindow *window;

    static void initialize(std::size_t width, std::size_t height) noexcept;

    static void clear() noexcept;
    static void swap() noexcept;

    [[nodiscard]] static std::size_t width() noexcept;
    [[nodiscard]] static std::size_t height() noexcept;

    [[nodiscard]] static float aspect_ratio() noexcept;

    [[nodiscard]] static gla::vec2 cursor_position() noexcept;

private:
    [[nodiscard]] static std::pair<int, int> dimensions() noexcept;
};

#endif // __SCREEN_H__
