#pragma once

#ifndef __BOUNDS_H__
#define __BOUNDS_H__

#include "def.h"
#include "shader.h"

class Bounds
{
public:
    Bounds(const std::vector<Vertex> &mesh_vertices, std::function<gla::mat4x4()> mesh_model) noexcept;

    enum struct Type
    {
        AABB, OBB
    };

    static inline std::shared_ptr<Shader> shader;

    void bind() noexcept;
    void render(Type type);

private:
    unsigned int vao, vbo, ebo;

    static constexpr std::array<gla::vec3, 8> vertices =
    {{
        { -0.5F, -0.5F,  0.5F }, {  0.5F, -0.5F,  0.5F },
        {  0.5F,  0.5F,  0.5F }, { -0.5F,  0.5F,  0.5F },

        { -0.5F, -0.5F, -0.5F }, {  0.5F, -0.5F, -0.5F },
        {  0.5F,  0.5F, -0.5F }, { -0.5F,  0.5F, -0.5F },
    }};

    static constexpr std::array<unsigned int, 24> indices =
    {
        // front square
        0, 1, 1, 2, 2, 3, 3, 0,

        // back square
        4, 5, 5, 6, 6, 7, 7, 4,

        // connecting edges
        0, 4, 1, 5, 2, 6, 3, 7,
    };

    gla::mat4x4 model;

    const std::vector<Vertex> &mesh_vertices;
    const std::function<gla::mat4x4()> mesh_model;

    void calculate_axis_aligned() noexcept;
    void calculate_oriented() noexcept;

    std::pair<gla::vec3, gla::vec3> local_bounds() const noexcept;

    gla::vec3 size(const gla::vec3 &min, const gla::vec3 &max) const noexcept;
    gla::vec3 center(const gla::vec3 &min, const gla::vec3 &max) const noexcept;
};

#endif // __BOUNDS_H__
