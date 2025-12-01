#pragma once

#ifndef __SHADOW_H__
#define __SHADOW_H__

#include "def.h"

class Shadow
{
public:
    static inline unsigned int fbo;
    static inline unsigned int shadow_map;

    static inline GLsizei shadow_width = 2048, shadow_height = 2048;

    static void initialize() noexcept;

private:
    static constexpr std::array<float, 4> border_color = { 1, 1, 1, 1 };
};

#endif // __SHADOW_H__
