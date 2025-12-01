#pragma once

#ifndef __QUAD_H__
#define __QUAD_H__

#include "def.h"
#include "shader.h"

class Quad
{
public:
    static inline std::shared_ptr<Shader> shader;

    static void initialize() noexcept
    {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        // vertex position
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, position)));

        // vertex normal
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, normal)));

        // vertex texture coordinates
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, uv)));

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    static void render() noexcept
    {
        shader->use();

        glBindVertexArray(vao);

        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

        glBindVertexArray(0);
    }

private:
    static inline unsigned int vao, vbo;

    static constexpr std::array<Vertex, 4> vertices =
    {{
        { gla::vec3(-1, -1, 0), gla::vec3::zero(), gla::vec2(0, 0) },
        { gla::vec3( 1, -1, 0), gla::vec3::zero(), gla::vec2(1, 0) },
        { gla::vec3( 1,  1, 0), gla::vec3::zero(), gla::vec2(1, 1) },
        { gla::vec3(-1,  1, 0), gla::vec3::zero(), gla::vec2(0, 1) },
    }};
};

#endif // __QUAD_H__
