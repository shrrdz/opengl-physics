#include "cloth.h"
#include "render.h"

Cloth::Cloth(Grid &&grid, const Transform &transform, float constraint_compliance)
    : grid(std::make_unique<Grid>(std::move(grid)))
    , mesh(std::make_unique<Mesh>(*this->grid, Render::materials.at("unlit_color"), transform))
{
    initialize(constraint_compliance);
}

void Cloth::initialize(float constraint_compliance)
{
    const std::size_t width = grid->width;
    const std::size_t height = grid->height;

    particles.reserve(width * height);

    // Σ structural = width * (height - 1) + height * (width - 1)
    // Σ shear      = 2 * (width - 1) * (height - 1)
    // Σ bending    = width * (height - 2) + height * (width - 2)
    constraints.reserve((6 * width * height) - (5 * width) - (5 * height) + 2);

    // initialize the cloth particles
    for (const Vertex &vertex : grid->vertices)
    {
        particles.emplace_back(new Particle(gla::vec3(mesh->model() * gla::vec4(vertex.position, 1)), 0.15F, false, false, false));
    }

    // initialize the cloth constraints
    for (auto y{0uz}; y < height; y++)
    {
        for (auto x{0uz}; x < width; x++)
        {
            std::size_t i = y * width + x;

            // structural constraints
            if (x < width - 1) constraints.emplace_back(new Constraint(particles[i], particles[i + 1], constraint_compliance, false));
            if (y < height - 1) constraints.emplace_back(new Constraint(particles[i], particles[i + width], constraint_compliance, false));

            // shear constraints
            if (y < height - 1 && x > 0) constraints.emplace_back(new Constraint(particles[i], particles[i + width - 1], constraint_compliance, false));
            if (y < height - 1 && x < width - 1) constraints.emplace_back(new Constraint(particles[i], particles[i + width + 1], constraint_compliance, false));

            // bending constraints
            if (x < width - 2) constraints.emplace_back(new Constraint(particles[i], particles[i + 2], constraint_compliance, false));
            if (y < height - 2) constraints.emplace_back(new Constraint(particles[i], particles[i + 2 * width], constraint_compliance, false));
        }
    }

    particles[0]->fixed = true;
    particles[width - 1]->fixed = true;
    particles[width * height - 1]->fixed = true;
    particles[width * (height - 1)]->fixed = true;
}

void Cloth::render(GLenum mode, bool fill, bool depth_pass)
{
    // the positions of the particles are in local space,
    // however, since the vertices of the cloth's mesh are later transformed into world space, it is needed to...
    const gla::mat4x4 model_delta = mesh->model() * mesh->model_previous.inverse();
    const gla::mat4x4 model_inverse = mesh->model().inverse();

    for (const auto &particle : particles)
    {
        // Transformations are applied to the mesh's vertices - not the particles.
        // multiplying the particle's positions by the model's delta ensures that it is actually possible
        // to apply transformations to the cloth without it drifting away at an exponential rate
        particle->current_position = gla::vec3(model_delta * gla::vec4(particle->current_position, 1));
        particle->previous_position = gla::vec3(model_delta * gla::vec4(particle->previous_position, 1));
    }

    // ...prevent applying model matrix twice by multiplying each of the mesh's vertices
    // by the inverse of its model before multiplying by its model again later on in the vertex shader
    mesh->update_vertices
    (
        [&](Vertex &vertex, std::size_t index) -> void
        {
            vertex.position = gla::vec3(model_inverse * gla::vec4(particles[index]->current_position, 1));
        }
    );

    // back-face culling is disabled for cloths by default
    mesh->render(mode, fill, false, depth_pass);
}
