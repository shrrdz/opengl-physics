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
