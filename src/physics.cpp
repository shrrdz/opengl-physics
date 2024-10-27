#include "physics.h"

void Physics::initialize()
{
    objects.resize(MAX_OBJECTS);

    for (Object &object : objects)
    {
        object.position = gla::vec3(gla::random(-4, 4), gla::random(-4, 4), gla::random(-4, 4));

        object.radius = 0.5F;
    }
}

void Physics::apply_gravity()
{
    for (int i = 0; i < active; i++)
    {
        objects[i].position.y -= GRAVITY * Tick::delta;
    }
}

void Physics::apply_collision()
{
    for (int i = 0; i < active; i++)
    {
        for (int j = i + 1; j < active; j++)
        {
            process_collision(objects[i], objects[j]);
        }
    }
}

void Physics::process_collision(Object &o0, Object &o1)
{
    const gla::vec3 delta = o0.position - o1.position;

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

    o0.position -= correction_vector;
    o1.position += correction_vector;
}

void Physics::apply_sphere_container(gla::vec3 &sphere_center, float sphere_radius)
{
    for (int i = 0; i < active; i++)
    {
        Object &object = objects[i];

        gla::vec3 delta = object.position - sphere_center;

        float distance = delta.length();
        float difference = sphere_radius - object.radius;

        if (distance > difference)
        {
            gla::vec3 normal = delta.normalized() * difference;

            object.position = sphere_center + normal;
        }
    }
}
