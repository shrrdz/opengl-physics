#pragma once

#ifndef __LIGHT_H__
#define __LIGHT_H__

#include "def.h"
#include "shader.h"

class Light
{
public:
    static void englighten(const Shader &shader);

    [[nodiscard]] static gla::mat4x4 view() noexcept;
    [[nodiscard]] static gla::mat4x4 projection() noexcept;

private:
    static void create_ambient(const gla::vec3 &color, float intensity, const Shader &shader);
    static void create_directional(const gla::vec3 &direction, const gla::vec3 &color, float intensity, const Shader &shader);
};

#endif // __LIGHT_H__
