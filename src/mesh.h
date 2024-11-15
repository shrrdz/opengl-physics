#pragma once

#include "def.h"
#include "shader.h"

class Mesh
{
public:
    Mesh(const std::vector<Vertex> &vertices, const Shader &shader);
    Mesh(const std::vector<Vertex> &vertices, const Shader &shader, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale);

    gla::vec3 position, rotation, scale;

    static inline std::vector<Mesh> meshes;

    void render(GLenum mode, bool fill, bool fullbright, const gla::vec3 &color);

private:
    unsigned int vao, vbo;

    std::vector<Vertex> vertices;

    Shader shader;

    void bind();
};
