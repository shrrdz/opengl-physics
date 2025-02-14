#pragma once

#include "def.h"

class Tick
{
public:
    static inline float delta;
    static inline float fixed_delta = 0.01F;

    static inline float unprocessed;

    static void update()
    {
        float current_tick = static_cast<float>(glfwGetTime());

        delta = current_tick - last_tick;
        last_tick = current_tick;
    }

    [[nodiscard]] static std::string FPS()
    {
        return std::to_string(static_cast<int>(1.0F / delta));
    }

    // used to interpolate between the previous and the current physics state
    [[nodiscard]] static float alpha()
    {
        return unprocessed / fixed_delta;
    }

private:
    static inline float last_tick;
};
