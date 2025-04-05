#include "mesh.h"

Mesh::Mesh(Model &&model, std::shared_ptr<Material> material, const Transform &transform)
{
    this->vertices = std::move(model.vertices);

    this->material = std::move(material);

    this->transform = transform;

    bind();
    bind_bounds();
}

Mesh::Mesh(const Grid &grid, std::shared_ptr<Material> material, const Transform &transform)
{
    this->vertices = grid.vertices;
    this->indices = grid.indices;

    this->material = std::move(material);

    this->transform = transform;

    bind();
    bind_bounds();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::shared_ptr<Material> material, const Transform &transform)
{
    this->vertices.assign(vertices.begin(), vertices.end());

    this->material = std::move(material);

    this->transform = transform;

    bind();
    bind_bounds();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::span<const unsigned int> indices, std::shared_ptr<Material> material, const Transform &transform)
{
    this->vertices.assign(vertices.begin(), vertices.end());
    this->indices.assign(indices.begin(), indices.end());

    this->material = std::move(material);

    this->transform = transform;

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

void Mesh::render(GLenum mode, bool fill, bool depth_pass) const
{
    material->apply(model(), depth_pass);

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
    return gla::model(transform.position, gla::radians(transform.rotation), transform.scale);
}
