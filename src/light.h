#pragma once

#include "def.h"
#include "shader.h"

class Light
{
public:
    static inline Shader shader;

    static void englighten();

private:
    static void create_ambient(const gla::vec3 &color, float intensity);
    static void create_directional(const gla::vec3 &direction, const gla::vec3 &color, float intensity);
};
