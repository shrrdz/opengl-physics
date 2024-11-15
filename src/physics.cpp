#include "physics.h"
#include "platonic.h"

void Physics::initialize()
{
    container_radius = 8;

    container_position = gla::vec3::zero();
    container_scale = gla::vec3(16, 16, 16);

    capacity = Platonic::Octahedron::vertices.size();

    particles.resize(capacity);

    for (int i = 0; i < capacity; i++)
    {
        Particle &particle = particles[i];

        particle.current_position = Platonic::Octahedron::vertices[i];
        particle.previous_position = particle.current_position;
        particle.acceleration = gla::vec3::zero();
    }

    constraints = Platonic::Octahedron::edges(particles);

    active = delayed ? 0 : capacity;
}

void Physics::update()
{
    if (active < capacity)
    {
        // instantiate a particle
        // with 2 frames in-between each instantiation
        if (count % 2 == 0)
        {
            active++;
        }

        count++;
    }

    for (int i = 0; i < active; i++)
    {
        apply_gravity(particles[i]);
        integrate(particles[i]);
    }

    for (Constraint &constraint : constraints)
    {
        solve_constraint(constraint);
    }

    for (int i = 0; i < active; i++)
    {
        for (int j = i + 1; j < active; j++)
        {
            process_collision(particles[i], particles[j]);
        }
    }

    for (int i = 0; i < active; i++)
    {
        apply_sphere_container(particles[i], container_position, container_radius);
    }
}

void Physics::apply_gravity(Particle &particle)
{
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
    // x(t) - x(t - Δt)
    gla::vec3 delta_position = particle.current_position - particle.previous_position;

    // a(t) * Δt^2
    particle.acceleration *= Tick::delta * Tick::delta;

    // store the current position as previous position for the next iteration
    particle.previous_position = particle.current_position;

    // x(t) + (x(t) - x(t - Δt)) = 2 * x(t) - x(t - Δt) ...
    particle.current_position += delta_position;

    // ... + a(t) * Δt^2
    particle.current_position += particle.acceleration;

    // reset the particle acceleration for the next iteration
    particle.acceleration = gla::vec3::zero();
}

void Physics::solve_constraint(Constraint &constraint)
{
    const gla::vec3 delta = constraint.p1->current_position - constraint.p0->current_position;

    const float distance = delta.length();

    const float correction_factor = 0.5F;

    const float correction = -(distance - constraint.rest_length);

    const gla::vec3 correction_vector = (delta / distance) * correction * correction_factor;

    constraint.p0->current_position -= correction_vector;
    constraint.p1->current_position += correction_vector;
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

    p0.current_position -= correction_vector;
    p1.current_position += correction_vector;
}

void Physics::apply_cube_container(Particle &particle, gla::vec3 &cube_center, gla::vec3 &cube_scale)
{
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

void Physics::apply_sphere_container(Particle &particle, gla::vec3 &sphere_center, float sphere_radius)
{
    gla::vec3 delta = particle.current_position - sphere_center;

    float distance = delta.length();
    float difference = sphere_radius - particle.radius;

    if (distance > difference)
    {
        gla::vec3 direction = delta.normalized() * difference;

        particle.current_position = sphere_center + direction;
    }
}
