#pragma once

#include "def.h"
#include "shader.h"

class Light
{
public:
    static inline std::shared_ptr<Shader> shader;

    static void englighten();

    [[nodiscard]] static gla::mat4x4 view();
    [[nodiscard]] static gla::mat4x4 projection();

private:
    static void create_ambient(const gla::vec3 &color, float intensity);
    static void create_directional(const gla::vec3 &direction, const gla::vec3 &color, float intensity);
};
