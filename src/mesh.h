#pragma once

#include "def.h"
#include "grid.h"
#include "model.h"
#include "shader.h"
#include "bounds.h"
#include "material.h"

class Mesh
{
public:
    Mesh(Model &&model, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform());

    Mesh(const Grid &grid, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform());

    Mesh(std::span<const Vertex> vertices, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform());

    Mesh(std::span<const Vertex> vertices, std::span<const unsigned int> indices, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform());

    std::unique_ptr<Bounds> bounds;

    std::shared_ptr<Material> material;

    Transform transform;

    void render(GLenum mode, bool fill, bool depth_pass) const;

private:
    unsigned int vao, vbo, ebo;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    [[nodiscard]] gla::mat4x4 model() const;

    void bind();
    void bind_bounds();
};
