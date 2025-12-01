#pragma once

#ifndef __MESH_H__
#define __MESH_H__

#include "def.h"
#include "grid.h"
#include "model.h"
#include "shader.h"
#include "bounds.h"
#include "material.h"

class Mesh
{
public:
    Mesh(std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform(), bool instanced = false);

    Mesh(Model &&model, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform(), bool instanced = false);

    Mesh(const Grid &grid, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform(), bool instanced = false);

    Mesh(std::span<const Vertex> vertices, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform(), bool instanced = false);

    Mesh(std::span<const Vertex> vertices, std::span<const unsigned int> indices, std::shared_ptr<Material> material = Material::missing(), const Transform &transform = Transform(), bool instanced = false);

    std::unique_ptr<Bounds> bounds;

    std::shared_ptr<Material> material;

    std::vector<Instance> instances;

    Transform transform;

    mutable gla::mat4x4 model_previous;

    [[nodiscard]] gla::mat4x4 model() const noexcept;

    void render(GLenum mode, bool fill, bool cull, bool depth_pass) const;

    void update(std::span<const Vertex> vertices);
    void update_vertices(const std::function<void(Vertex &vertex, std::size_t index)> &function);

    void update_instances() const noexcept;

private:
    unsigned int vao, vbo, ebo;
    unsigned int vbo_instanced;

    bool instanced;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    void bind() noexcept;
    void bind_bounds();

    void initialize();
};

#endif // __MESH_H__
