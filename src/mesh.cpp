#include "mesh.h"
#include "light.h"
#include "observer.h"

Mesh::Mesh(const std::vector<Vertex> &vertices, std::shared_ptr<Material> material)
{
    this->vertices = vertices;
    this->material = std::move(material);

    position = gla::vec3::zero();
    rotation = gla::vec3::zero();
    scale = gla::vec3(1, 1, 1);

    bind();
    bind_bounds();
}

Mesh::Mesh(const std::vector<Vertex> &vertices, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale)
{
    this->vertices = vertices;
    this->material = std::move(material);

    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    bind();
    bind_bounds();
}

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, std::shared_ptr<Material> material)
{
    this->vertices = vertices;
    this->indices = indices;
    this->material = std::move(material);

    position = gla::vec3::zero();
    rotation = gla::vec3::zero();
    scale = gla::vec3(1, 1, 1);

    bind();
    bind_bounds();
}

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale)
{
    this->vertices = vertices;
    this->indices = indices;
    this->material = std::move(material);

    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    bind();
    bind_bounds();
}

Mesh::Mesh(const Grid &grid, std::shared_ptr<Material> material)
{
    this->vertices = grid.vertices;
    this->indices = grid.indices;
    this->material = std::move(material);

    position = gla::vec3::zero();
    rotation = gla::vec3::zero();
    scale = gla::vec3(1, 1, 1);

    bind();
    bind_bounds();
}

Mesh::Mesh(const Grid &grid, std::shared_ptr<Material> material, const gla::vec3 &position, const gla::vec3 &rotation, const gla::vec3 &scale)
{
    this->vertices = grid.vertices;
    this->indices = grid.indices;
    this->material = std::move(material);

    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    bind();
    bind_bounds();
}

void Mesh::bind()
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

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
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Mesh::bind_bounds()
{
    bounds = std::make_unique<Bounds>(vertices, [this]() -> gla::mat4x4 { return model(); });

    bounds->bind();
}

void Mesh::render(GLenum mode, bool fill) const
{
    material->apply(model());

    glBindVertexArray(vao);

    if (!fill)
    {
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }

    if (indices.empty())
    {
        glDrawArrays(mode, 0, static_cast<GLsizei>(vertices.size()));
    }
    else
    {
        glDrawElements(mode, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
    }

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
