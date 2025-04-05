#pragma once

#include "def.h"
#include "shader.h"

class Bounds
{
public:
    Bounds(std::span<const Vertex> mesh_vertices, std::function<gla::mat4x4()> mesh_model);

    enum struct Type
    {
        AABB, OBB
    };

    static inline std::shared_ptr<Shader> shader;

    void bind();
    void render(Type type);

private:
    unsigned int vao, vbo, ebo;

    static std::array<gla::vec3, 8> vertices;
    static std::array<unsigned int, 24> indices;

    gla::mat4x4 model;

    std::span<const Vertex> mesh_vertices;
    const std::function<gla::mat4x4()> mesh_model;

    void calculate_axis_aligned();
    void calculate_oriented();

    std::pair<gla::vec3, gla::vec3> local_bounds() const;

    gla::vec3 size(const gla::vec3 &min, const gla::vec3 &max) const;
    gla::vec3 center(const gla::vec3 &min, const gla::vec3 &max) const;
};
