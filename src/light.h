#pragma once

#include "def.h"
#include "shader.h"

class Light
{
public:
    static void englighten(const Shader &shader);

private:
    static void create_ambient(const gla::vec3 &color, float intensity, const Shader &shader);
    static void create_directional(const gla::vec3 &direction, const gla::vec3 &color, float intensity, const Shader &shader);
};
