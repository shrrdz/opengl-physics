#pragma once

#include "def.h"
#include "shader.h"

class Material
{
public:
    Material(const Shader &shader);
    Material(const gla::vec3 &color, bool textured, bool fullbright, const Shader &shader);

    void apply(const gla::mat4x4 &model) const;

private:
    Shader shader;

    gla::vec3 color;

    bool textured, fullbright;
};
