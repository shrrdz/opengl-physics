#include "bounds.h"
#include "observer.h"

std::array<gla::vec3, 8> Bounds::vertices =
{{
    { -0.5F, -0.5F,  0.5F }, {  0.5F, -0.5F,  0.5F },
    {  0.5F,  0.5F,  0.5F }, { -0.5F,  0.5F,  0.5F },

    { -0.5F, -0.5F, -0.5F }, {  0.5F, -0.5F, -0.5F },
    {  0.5F,  0.5F, -0.5F }, { -0.5F,  0.5F, -0.5F },
}};

std::array<unsigned int, 24> Bounds::indices =
{
    // front square
    0, 1, 1, 2, 2, 3, 3, 0,

    // back square
    4, 5, 5, 6, 6, 7, 7, 4,

    // connecting edges
    0, 4, 1, 5, 2, 6, 3, 7,
};

Bounds::Bounds(std::span<const Vertex> mesh_vertices, std::function<gla::mat4x4()> mesh_model)
{
    this->mesh_vertices = mesh_vertices;
    this->mesh_model = mesh_model;
}

void Bounds::bind()
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(gla::vec3), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(gla::vec3), reinterpret_cast<void *>(0));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Bounds::render(Type type)
{
    if (mesh_vertices.empty())
    {
        return;
    }

    gla::mat4x4 model_matrix;

    switch (type)
    {
        case Type::AABB:
            calculate_axis_aligned();
            model_matrix = model;
        break;

        case Type::OBB:
            calculate_oriented();
            model_matrix = mesh_model() * model;
        break;
    }

    shader->use();

    shader->set("model", model_matrix);
    shader->set("view", Observer::view.view());
    shader->set("projection", Observer::view.projection());

    shader->set("color", COLOR_BOUNDS);

    shader->set("textured", false);
    shader->set("fullbright", true);

    glBindVertexArray(vao);

    glDrawElements(GL_LINES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
}

void Bounds::calculate_axis_aligned()
{
    const auto [min, max] = local_bounds();

    // local OBB corners
    const std::array<gla::vec3, 8> local_corners =
    {{
        { min.x, min.y, min.z }, { min.x, min.y, max.z },
        { min.x, max.y, min.z }, { min.x, max.y, max.z },
        { max.x, min.y, min.z }, { max.x, min.y, max.z },
        { max.x, max.y, min.z }, { max.x, max.y, max.z },
    }};

    gla::vec3 min_world = gla::vec3(std::numeric_limits<float>::max());
    gla::vec3 max_world = gla::vec3(std::numeric_limits<float>::lowest());

    const gla::mat4x4 mesh_model_matrix = mesh_model();

    for (const gla::vec3 &corner_local : local_corners)
    {
        const gla::vec3 corner_world = gla::vec3(mesh_model_matrix * gla::vec4(corner_local, 1));

        min_world = gla::vec3::min(min_world, corner_world);
        max_world = gla::vec3::max(max_world, corner_world);
    }

    model = gla::translate(gla::mat4x4::identity(), center(min_world, max_world)) * gla::scale(gla::mat4x4::identity(), size(min_world, max_world));
}

void Bounds::calculate_oriented()
{
    const auto [min, max] = local_bounds();

    model = gla::translate(gla::mat4x4::identity(), center(min, max)) * gla::scale(gla::mat4x4::identity(), size(min, max));
}

std::pair<gla::vec3, gla::vec3> Bounds::local_bounds() const
{
    gla::vec3 min = gla::vec3(std::numeric_limits<float>::max());
    gla::vec3 max = gla::vec3(std::numeric_limits<float>::lowest());

    for (const Vertex &vertex : mesh_vertices)
    {
        min = gla::vec3::min(min, vertex.position);
        max = gla::vec3::max(max, vertex.position);
    }

    return std::make_pair(min, max);
}

gla::vec3 Bounds::size(const gla::vec3 &min, const gla::vec3 &max) const
{
    return (max - min);
}

gla::vec3 Bounds::center(const gla::vec3 &min, const gla::vec3 &max) const
{
    return (min + max) * 0.5F;
}
