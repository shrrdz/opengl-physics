#pragma once

#ifndef __TICK_H__
#define __TICK_H__

#include "def.h"

class Tick
{
public:
    static inline float delta;
    static inline float fixed_delta = 0.01F;

    static inline float unprocessed;

    static void update() noexcept
    {
        const float current_tick = elapsed();

        delta = current_tick - last_tick;
        last_tick = current_tick;
    }

    [[nodiscard]] static float elapsed() noexcept
    {
        return static_cast<float>(glfwGetTime());
    }

    [[nodiscard]] static std::string FPS()
    {
        return std::to_string(static_cast<int>(1.0F / delta));
    }

    // used to interpolate between the previous and the current physics state
    [[nodiscard]] static float alpha() noexcept
    {
        return unprocessed / fixed_delta;
    }

private:
    static inline float last_tick;
};

#endif // __TICK_H__
