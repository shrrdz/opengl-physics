#include "physics.h"

void Physics::initialize()
{
    object.position = gla::vec3(0, 5, 0);

    object.radius = 0.5F;
}

void Physics::apply_gravity()
{
    object.position.y -= GRAVITY * Tick::delta;
}

void Physics::apply_sphere_container(gla::vec3 &sphere_center, float sphere_radius)
{
    gla::vec3 delta = object.position - sphere_center;

    float distance = delta.length();
    float difference = sphere_radius - object.radius;

    if (distance > difference)
    {
        gla::vec3 normal = delta.normalized() * difference;

        object.position = sphere_center + normal;
    }
}
