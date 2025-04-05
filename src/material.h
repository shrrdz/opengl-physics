#pragma once

#include "def.h"
#include "shader.h"

class Material
{
public:
    Material(const gla::vec3 &color, bool fog, bool textured, bool fullbright, std::shared_ptr<Shader> shader);

    void apply(const gla::mat4x4 &model, bool depth_pass) const;

private:
    std::shared_ptr<Shader> shader;

    gla::vec3 color;

    bool fog, textured, fullbright;
};
