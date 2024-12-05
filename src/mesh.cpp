#include "mesh.h"
#include "light.h"
#include "observer.h"

Mesh::Mesh(const std::vector<Vertex> &vertices)
{
    this->vertices = vertices;

    position = gla::vec3::zero();
    rotation = gla::vec3::zero();
    scale = gla::vec3(1, 1, 1);

    bind();

    meshes.push_back(*this);
}

Mesh::Mesh(const std::vector<Vertex> &vertices, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale)
{
    this->vertices = vertices;

    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    bind();

    meshes.push_back(*this);
}

void Mesh::bind()
{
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
}

void Mesh::render(GLenum mode, bool fill, bool textured, bool fullbright, const gla::vec3 &color, const Shader &shader)
{
    shader.use();

    shader.set("model", model());
    shader.set("view", Observer::view.view());
    shader.set("projection", Observer::view.projection());

    shader.set("view_light", Light::view());
    shader.set("projection_light", Light::projection());

    shader.set("color", color);

    shader.set("textured", textured);
    shader.set("fullbright", fullbright);

    glBindVertexArray(vao);

    if (!fill)
    {
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }

    glDrawArrays(mode, 0, vertices.size());

    if (!fill)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glEnable(GL_CULL_FACE);
    }

    glBindVertexArray(0);
}

gla::mat4x4 Mesh::model() const
{
    return gla::model(position, gla::radians(rotation), scale);
}
