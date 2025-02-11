#include "physics.h"
#include "platonic.h"

void Physics::initialize()
{
    container_radius = 8;

    container_position = gla::vec3::zero();
    container_scale = gla::vec3(16, 16, 16);

    capacity = Platonic::Octahedron::vertices.size();

    // pre-allocate the requested capacity to avoid
    // possible reallocation and copying of the elements to a different memory block
    particles.reserve(capacity);

    add_solid<Platonic::Octahedron>();

    active = delayed ? 0 : particles.size();
}

void Physics::update()
{
    // skip the first tick
    // to avoid a huge delta value right after the screen initialization
    if (initial)
    {
        initial = false;

        return;
    }

    if (active < particles.size())
    {
        // instantiate a particle
        // with 2 frames in-between each instantiation
        if (count % 2 == 0)
        {
            active++;
        }

        count++;
    }

    for (auto i{0uz}; i < active; i++)
    {
        apply_gravity(particles[i]);
        integrate(particles[i]);
    }

    for (const Constraint &constraint : constraints)
    {
        solve_constraint(constraint);
    }

    for (auto i{0uz}; i < active; i++)
    {
        for (auto j{i + 1uz}; j < active; j++)
        {
            process_collision(particles[i], particles[j]);
        }
    }

    for (auto i{0uz}; i < active; i++)
    {
        apply_sphere_container(particles[i], container_position, container_radius);
    }
}

void Physics::add_burst(std::size_t batch_size)
{
    // prevent overflow of the pre-allocated vector capacity
    const std::size_t available_space = particles.capacity() - particles.size();
    const std::size_t actual_batch_size = std::min(available_space, batch_size);

    const std::size_t offset = particles.size();

    particles.resize(offset + actual_batch_size);

    for (auto i{0uz}; i < actual_batch_size; i++)
    {
        Particle &particle = particles[i + offset];

        particle.current_position = gla::vec3(gla::random(-1.0F, 1.0F), gla::random(-1.0F, 1.0F), gla::random(-1.0F, 1.0F));
        particle.previous_position = particle.current_position;
        particle.acceleration = gla::vec3::zero();
    }
}

template <typename T>
void Physics::add_solid()
{
    const std::size_t available_space = particles.capacity() - particles.size();

    // don't add the solid if it has more vertices
    // than the available space in the vector
    if (available_space < T::vertices.size())
    {
        return;
    }

    const std::size_t offset = particles.size();

    for (const gla::vec3 &vertex : T::vertices)
    {
        particles.emplace_back({ vertex });
    }

    for (const std::pair<unsigned int, unsigned int> &edge : T::edges)
    {
        constraints.emplace_back({ &particles[edge.first + offset], &particles[edge.second + offset] });
    }
}

void Physics::apply_gravity(Particle &particle)
{
    if (particle.fixed)
    {
        return;
    }

    particle.acceleration.y -= GRAVITY;
}

/*
    following the Verlet integration formula:

        x(t + Δt) = 2 * x(t) - x(t - Δt) + a(t) * Δt^2

    t           :: tick
    Δt          :: delta tick
    x(t)        :: current position
    x(t + Δt)   :: next position
    x(t - Δt)   :: previous position
    a(t)        :: acceleration
*/
void Physics::integrate(Particle &particle)
{
    if (particle.fixed)
    {
        return;
    }

    // store the current position before it's updated
    gla::vec3 stored_position = particle.current_position;

    // a(t) * Δt^2
    particle.acceleration *= Tick::delta * Tick::delta;

    // x(t + Δt) = 2 * x(t) - x(t - Δt) ...
    particle.current_position += particle.current_position - particle.previous_position;

    // ... + a(t) * Δt^2
    particle.current_position += particle.acceleration;

    // assign the stored position to previous position for the next iteration
    particle.previous_position = stored_position;

    // reset the particle's acceleration for the next iteration
    particle.acceleration = gla::vec3::zero();
}

void Physics::solve_constraint(const Constraint &constraint)
{
    const gla::vec3 delta = constraint.p1->current_position - constraint.p0->current_position;

    const float distance = delta.length();

    const float correction_factor = 0.5F;

    const float correction = -(distance - constraint.rest_length);

    const gla::vec3 correction_vector = (delta / distance) * correction * correction_factor;

    if (!constraint.p0->fixed) constraint.p0->current_position -= correction_vector;
    if (!constraint.p1->fixed) constraint.p1->current_position += correction_vector;
}

void Physics::process_collision(Particle &p0, Particle &p1)
{
    const gla::vec3 delta = p1.current_position - p0.current_position;

    const float tolerance = p0.radius + p1.radius;
    const float squared_distance = delta.squared_length();

    if (squared_distance > tolerance * tolerance)
    {
        return;
    }

    const float correction_factor = 0.5F;

    const float distance = std::sqrt(squared_distance);
    const float overlap = tolerance - distance;

    const gla::vec3 correction_vector = (delta / distance) * overlap * correction_factor;

    if (!p0.fixed) p0.current_position -= correction_vector;
    if (!p1.fixed) p1.current_position += correction_vector;

}

void Physics::apply_cube_container(Particle &particle, const gla::vec3 &cube_center, const gla::vec3 &cube_scale)
{
    if (particle.fixed)
    {
        return;
    }

    gla::vec3 half_scale = cube_scale * 0.5F;

    // x-axis check
    if (particle.current_position.x - particle.radius < cube_center.x - half_scale.x)
    {
        particle.current_position.x = cube_center.x - half_scale.x + particle.radius;
    }
    else if (particle.current_position.x + particle.radius > cube_center.x + half_scale.x)
    {
        particle.current_position.x = cube_center.x + half_scale.x - particle.radius;
    }

    // y-axis check
    if (particle.current_position.y - particle.radius < cube_center.y - half_scale.y)
    {
        particle.current_position.y = cube_center.y - half_scale.y + particle.radius;
    }
    else if (particle.current_position.y + particle.radius > cube_center.y + half_scale.y)
    {
        particle.current_position.y = cube_center.y + half_scale.y - particle.radius;
    }

    // z-axis check
    if (particle.current_position.z - particle.radius < cube_center.z - half_scale.z)
    {
        particle.current_position.z = cube_center.z - half_scale.z + particle.radius;
    }
    else if (particle.current_position.z + particle.radius > cube_center.z + half_scale.z)
    {
        particle.current_position.z = cube_center.z + half_scale.z - particle.radius;
    }
}

void Physics::apply_sphere_container(Particle &particle, const gla::vec3 &sphere_center, float sphere_radius)
{
    if (particle.fixed)
    {
        return;
    }

    gla::vec3 delta = particle.current_position - sphere_center;

    float distance = delta.length();
    float difference = sphere_radius - particle.radius;

    if (distance > difference)
    {
        gla::vec3 direction = delta.normalized() * difference;

        particle.current_position = sphere_center + direction;
    }
}
