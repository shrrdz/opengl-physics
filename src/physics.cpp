#include "physics.h"
#include "platonic.h"

void Physics::initialize()
{
    container_radius = 8;

    container_position = gla::vec3::zero();
    container_scale = gla::vec3(16, 16, 16);

    capacity = Platonic::Tetrahedron::vertices.size();

    objects.resize(capacity);

    for (int i = 0; i < capacity; i++)
    {
        Object &object = objects[i];

        object.current_position = Platonic::Tetrahedron::vertices[i];
        object.previous_position = object.current_position;
        object.acceleration = gla::vec3::zero();
    }

    constraints = Platonic::Tetrahedron::edges(objects);

    active = delayed ? 0 : capacity;
}

void Physics::update()
{
    if (active < capacity)
    {
        // instantiate an object
        // with 2 frames in-between each instantiation
        if (count % 2 == 0)
        {
            active++;
        }

        count++;
    }

    for (int i = 0; i < active; i++)
    {
        apply_gravity(objects[i]);
        integrate(objects[i]);
    }

    for (Constraint &constraint : constraints)
    {
        solve_constraint(constraint);
    }

    for (int i = 0; i < active; i++)
    {
        for (int j = i + 1; j < active; j++)
        {
            process_collision(objects[i], objects[j]);
        }
    }

    for (int i = 0; i < active; i++)
    {
        apply_sphere_container(objects[i], container_position, container_radius);
    }
}

void Physics::apply_gravity(Object &object)
{
    object.acceleration.y -= GRAVITY;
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
void Physics::integrate(Object &object)
{
    // x(t) - x(t - Δt)
    gla::vec3 delta_position = object.current_position - object.previous_position;

    // a(t) * Δt^2
    object.acceleration *= Tick::delta * Tick::delta;

    // store the current position as previous position for the next iteration
    object.previous_position = object.current_position;

    // x(t) + (x(t) - x(t - Δt)) = 2 * x(t) - x(t - Δt) ...
    object.current_position += delta_position;

    // ... + a(t) * Δt^2
    object.current_position += object.acceleration;

    // reset the object acceleration for the next iteration
    object.acceleration = gla::vec3::zero();
}

void Physics::solve_constraint(Constraint &constraint)
{
    const gla::vec3 delta = constraint.o1->current_position - constraint.o0->current_position;

    const float distance = delta.length();

    const float correction_factor = 0.5F;

    const float correction = -(distance - constraint.rest_length);

    const gla::vec3 correction_vector = (delta / distance) * correction * correction_factor;

    constraint.o0->current_position -= correction_vector;
    constraint.o1->current_position += correction_vector;
}

void Physics::process_collision(Object &o0, Object &o1)
{
    const gla::vec3 delta = o0.current_position - o1.current_position;

    const float tolerance = o0.radius + o1.radius;
    const float squared_distance = delta.squared_length();

    if (squared_distance > tolerance * tolerance)
    {
        return;
    }

    const float correction_factor = 0.5F;

    const float distance = std::sqrt(squared_distance);
    const float overlap = tolerance - distance;

    const gla::vec3 correction_vector = (delta / distance) * overlap * correction_factor;

    o0.current_position -= correction_vector;
    o1.current_position += correction_vector;
}

void Physics::apply_cube_container(Object &object, gla::vec3 &cube_center, gla::vec3 &cube_scale)
{
    gla::vec3 half_scale = cube_scale * 0.5F;

    // x-axis check
    if (object.current_position.x - object.radius < cube_center.x - half_scale.x)
    {
        object.current_position.x = cube_center.x - half_scale.x + object.radius;
    }
    else if (object.current_position.x + object.radius > cube_center.x + half_scale.x)
    {
        object.current_position.x = cube_center.x + half_scale.x - object.radius;
    }

    // y-axis check
    if (object.current_position.y - object.radius < cube_center.y - half_scale.y)
    {
        object.current_position.y = cube_center.y - half_scale.y + object.radius;
    }
    else if (object.current_position.y + object.radius > cube_center.y + half_scale.y)
    {
        object.current_position.y = cube_center.y + half_scale.y - object.radius;
    }

    // z-axis check
    if (object.current_position.z - object.radius < cube_center.z - half_scale.z)
    {
        object.current_position.z = cube_center.z - half_scale.z + object.radius;
    }
    else if (object.current_position.z + object.radius > cube_center.z + half_scale.z)
    {
        object.current_position.z = cube_center.z + half_scale.z - object.radius;
    }
}

void Physics::apply_sphere_container(Object &object, gla::vec3 &sphere_center, float sphere_radius)
{
    gla::vec3 delta = object.current_position - sphere_center;

    float distance = delta.length();
    float difference = sphere_radius - object.radius;

    if (distance > difference)
    {
        gla::vec3 direction = delta.normalized() * difference;

        object.current_position = sphere_center + direction;
    }
}
