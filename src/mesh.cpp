#include "mesh.h"
#include "render.h"

Mesh::Mesh(const std::vector<Vertex> &vertices, const Shader &shader, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale)
{
    this->vertices = vertices;
    this->shader = shader;

    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // vertex position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) 0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    meshes.push_back(*this);
}

void Mesh::render()
{
    shader.use();

    shader.set("model", gla::model(position, gla::radians(rotation), scale));
    shader.set("view", Render::view.view());
    shader.set("projection", Render::view.projection());

    glBindVertexArray(vao);

    glDrawArrays(GL_TRIANGLES, 0, (GLsizei) vertices.size());

    glBindVertexArray(0);
}
