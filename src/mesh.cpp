#include "mesh.h"

Mesh::Mesh(Model &&model, std::shared_ptr<Material> material, const Transform &transform)
    : material(std::move(material))
    , transform(transform)
    , vertices(std::move(model.vertices))
    , indices(std::move(model.indices))
{
    initialize();
}

Mesh::Mesh(const Grid &grid, std::shared_ptr<Material> material, const Transform &transform)
    : material(std::move(material))
    , transform(transform)
    , vertices(grid.vertices)
    , indices(grid.indices)
{
    initialize();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::shared_ptr<Material> material, const Transform &transform)
    : material(std::move(material))
    , transform(transform)
    , vertices(vertices.begin(), vertices.end())
{
    initialize();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::span<const unsigned int> indices, std::shared_ptr<Material> material, const Transform &transform)
    : material(std::move(material))
    , transform(transform)
    , vertices(vertices.begin(), vertices.end())
    , indices(indices.begin(), indices.end())
{
    initialize();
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

void Mesh::initialize()
{
    bind();
    bind_bounds();

    model_previous = model();
}

void Mesh::render(GLenum mode, bool fill, bool cull, bool depth_pass) const
{
    material->apply(model(), depth_pass);

    model_previous = model();

    glBindVertexArray(vao);

    if (!fill || !cull)
    {
        glDisable(GL_CULL_FACE);
    }

    if (!fill)
    {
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
    }

    if (!fill || !cull)
    {
        glEnable(GL_CULL_FACE);
    }

    glBindVertexArray(0);
}

void Mesh::update(std::span<const Vertex> vertices)
{
    this->vertices.assign(vertices.begin(), vertices.end());

    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(GL_ARRAY_BUFFER, this->vertices.size() * sizeof(Vertex), this->vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::update_vertices(const std::function<void(Vertex &vertex, std::size_t index)> &function)
{
    for (auto i{0uz}; i < vertices.size(); i++)
    {
        function(vertices[i], i);
    }

    update(vertices);
}

gla::mat4x4 Mesh::model() const
{
    return gla::model(transform.position, gla::radians(transform.rotation), transform.scale);
}
