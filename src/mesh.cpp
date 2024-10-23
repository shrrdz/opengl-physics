#include "mesh.h"
#include "observer.h"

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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(0));

    // vertex normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(3 * sizeof(float)));

    // vertex texture coordinates
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(6 * sizeof(float)));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    meshes.push_back(*this);
}

void Mesh::render()
{
    shader.use();

    shader.set("model", gla::model(position, gla::radians(rotation), scale));
    shader.set("view", Observer::view.view());
    shader.set("projection", Observer::view.projection());

    glBindVertexArray(vao);

    glDrawArrays(GL_TRIANGLES, 0, (GLsizei) vertices.size());

    glBindVertexArray(0);
}
