#pragma once

#include "def.h"
#include "grid.h"
#include "shader.h"
#include "bounds.h"
#include "material.h"

class Mesh
{
public:
    Mesh(const std::vector<Vertex> &vertices, std::shared_ptr<Material> material);
    Mesh(const std::vector<Vertex> &vertices, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale);

    Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, std::shared_ptr<Material> material);
    Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale);

    Mesh(const Grid &grid, std::shared_ptr<Material> material);
    Mesh(const Grid &grid, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale);

    std::unique_ptr<Bounds> bounds;

    std::shared_ptr<Material> material;

    gla::vec3 position, rotation, scale;

    void render(GLenum mode, bool fill) const;

private:
    unsigned int vao, vbo, ebo;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    [[nodiscard]] gla::mat4x4 model() const;

    void bind();
    void bind_bounds();
};
