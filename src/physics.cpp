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
