#include "render.h"
#include "mesh.h"
#include "model.h"
#include "light.h"
#include "physics.h"

void Render::initialize()
{
    shader.load("phong");

    Light::shader = shader;

    Mesh object = Mesh(Model("sphere.obj").vertices, shader);

    shader.load("standard");

    Mesh container = Mesh(Model("cube.obj").vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(16, 16, 16));

    Physics::initialize();
}

void Render::render()
{
    Light::englighten();

    if (Physics::active < MAX_OBJECTS)
    {
        // instantiate an object
        // with 2 frames in-between each instantiation
        if (Physics::count % 2 == 0)
        {
            Physics::active++;
        }

        Physics::count++;
    }

    Physics::apply_gravity();
    Physics::apply_collision();
    Physics::apply_cube_container(Mesh::meshes[1].position, Mesh::meshes[1].scale);

    for (int i = 0; i < Physics::active; i++)
    {
        Object &object = Physics::objects[i];

        Mesh::meshes[0].position = object.position;
        Mesh::meshes[0].scale = static_cast<gla::vec3>(object.radius) * 2.0F;

        Mesh::meshes[0].render(GL_TRIANGLES, true);
    }

    Mesh::meshes[1].render(GL_TRIANGLES, false);
}
