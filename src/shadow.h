#pragma once

#include "def.h"

class Shadow
{
public:
    static inline unsigned int fbo;
    static inline unsigned int shadow_map;
    static inline unsigned int shadow_width = 2048, shadow_height = 2048;

    static void initialize();

private:
    static inline std::array<float, 4> border_color = { 1, 1, 1, 1 };
};
