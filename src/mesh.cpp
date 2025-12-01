#include "mesh.h"

Mesh::Mesh(std::shared_ptr<Material> material, const Transform &transform, bool instanced)
    : material(std::move(material))
    , transform(transform)
    , instanced(instanced)
{
    initialize();
}

Mesh::Mesh(Model &&model, std::shared_ptr<Material> material, const Transform &transform, bool instanced)
    : material(std::move(material))
    , transform(transform)
    , instanced(instanced)
    , vertices(std::move(model.vertices))
    , indices(std::move(model.indices))
{
    initialize();
}

Mesh::Mesh(const Grid &grid, std::shared_ptr<Material> material, const Transform &transform, bool instanced)
    : material(std::move(material))
    , transform(transform)
    , instanced(instanced)
    , vertices(grid.vertices)
    , indices(grid.indices)
{
    initialize();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::shared_ptr<Material> material, const Transform &transform, bool instanced)
    : material(std::move(material))
    , transform(transform)
    , instanced(instanced)
    , vertices(vertices.begin(), vertices.end())
{
    initialize();
}

Mesh::Mesh(std::span<const Vertex> vertices, std::span<const unsigned int> indices, std::shared_ptr<Material> material, const Transform &transform, bool instanced)
    : material(std::move(material))
    , transform(transform)
    , instanced(instanced)
    , vertices(vertices.begin(), vertices.end())
    , indices(indices.begin(), indices.end())
{
    initialize();
}

void Mesh::bind() noexcept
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, position)));

    // vertex normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, normal)));

    // vertex texture coordinates
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void *>(offsetof(Vertex, uv)));

    if (instanced)
    {
        glGenBuffers(1, &vbo_instanced);

        glBindBuffer(GL_ARRAY_BUFFER, vbo_instanced);

        // instance position
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Instance), reinterpret_cast<void *>(offsetof(Instance, position)));

        // instance scale
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(Instance), reinterpret_cast<void *>(offsetof(Instance, scale)));

        glVertexAttribDivisor(3, 1);
        glVertexAttribDivisor(4, 1);
    }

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
    material->apply(model(), depth_pass, instanced);

    model_previous = model();

    if (instanced)
    {
        update_instances();
    }

    const auto count = indices.empty() ? static_cast<GLsizei>(vertices.size()) : static_cast<GLsizei>(indices.size());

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
        instanced ? glDrawArraysInstanced(mode, 0, count, instances.size()) : glDrawArrays(mode, 0, count);
    }
    else
    {
        instanced ? glDrawElementsInstanced(mode, count, GL_UNSIGNED_INT, 0, instances.size()) : glDrawElements(mode, count, GL_UNSIGNED_INT, 0);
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

void Mesh::update_instances() const noexcept
{
    glBindBuffer(GL_ARRAY_BUFFER, vbo_instanced);

    glBufferData(GL_ARRAY_BUFFER, instances.size() * sizeof(Instance), instances.data(), GL_STREAM_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

gla::mat4x4 Mesh::model() const noexcept
{
    return gla::model(transform.position, gla::radians(transform.rotation), transform.scale);
}
