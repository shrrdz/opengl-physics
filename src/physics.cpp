#include "physics.h"
#include "mesh.h"

void Physics::initialize()
{
    objects.resize(MAX_OBJECTS);

    for (Object &object : objects)
    {
        object.position = gla::vec3(gla::random(-8, 8), gla::random(-8, 8), gla::random(-8, 8));

        object.radius = 0.5F;
    }
}

void Physics::update()
{
    if (active < MAX_OBJECTS)
    {
        // instantiate an object
        // with 2 frames in-between each instantiation
        if (count % 2 == 0)
        {
            active++;
        }

        count++;
    }

    apply_gravity();
    apply_collision();
    apply_cube_container(Mesh::meshes[1].position, Mesh::meshes[1].scale);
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

void Physics::apply_cube_container(gla::vec3 &cube_center, gla::vec3 &cube_scale)
{
    for (int i = 0; i < active; i++)
    {
        Object &object = objects[i];

        gla::vec3 half_scale = cube_scale * 0.5F;

        // x-axis check
        if (object.position.x - object.radius < cube_center.x - half_scale.x)
        {
            object.position.x = cube_center.x - half_scale.x + object.radius;
        }
        else if (object.position.x + object.radius > cube_center.x + half_scale.x)
        {
            object.position.x = cube_center.x + half_scale.x - object.radius;
        }

        // y-axis check
        if (object.position.y - object.radius < cube_center.y - half_scale.y)
        {
            object.position.y = cube_center.y - half_scale.y + object.radius;
        }
        else if (object.position.y + object.radius > cube_center.y + half_scale.y)
        {
            object.position.y = cube_center.y + half_scale.y - object.radius;
        }

        // z-axis check
        if (object.position.z - object.radius < cube_center.z - half_scale.z)
        {
            object.position.z = cube_center.z - half_scale.z + object.radius;
        }
        else if (object.position.z + object.radius > cube_center.z + half_scale.z)
        {
            object.position.z = cube_center.z + half_scale.z - object.radius;
        }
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
