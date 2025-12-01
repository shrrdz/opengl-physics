#pragma once

#ifndef __MATERIAL_H__
#define __MATERIAL_H__

#include "def.h"
#include "shader.h"

class Material
{
public:
    Material(const gla::vec3 &color, bool fog, bool textured, bool fullbright, std::shared_ptr<Shader> shader, std::shared_ptr<Shader> shader_instance) noexcept;

    void apply(const gla::mat4x4 &model, bool depth_pass, bool instanced) const;

    static const std::shared_ptr<Material> &missing();

private:
    std::shared_ptr<Shader> shader, shader_instanced;

    gla::vec3 color;

    bool fog, textured, fullbright;
};

#endif // __MATERIAL_H__
