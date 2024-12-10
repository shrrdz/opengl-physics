#pragma once

#include "def.h"
#include "shader.h"

class Mesh
{
public:
    Mesh(const std::vector<Vertex> &vertices);
    Mesh(const std::vector<Vertex> &vertices, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale);

    gla::vec3 position, rotation, scale;

    static inline std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;

    void render(GLenum mode, bool fill, bool textured, bool fullbright, const gla::vec3 &color, const Shader &shader);

private:
    unsigned int vao, vbo;

    std::vector<Vertex> vertices;

    [[nodiscard]] gla::mat4x4 model() const;

    void bind();
};
