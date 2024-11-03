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

    Mesh container = Mesh(Model("sphere.obj").vertices, shader, Physics::container_position, gla::vec3(0, 0, 0), gla::vec3(Physics::container_radius) * 2.0F);
}

void Render::render()
{
    Light::englighten();

    for (int i = 0; i < Physics::active; i++)
    {
        Object &object = Physics::objects[i];

        Mesh::meshes[0].position = object.current_position;
        Mesh::meshes[0].scale = static_cast<gla::vec3>(object.radius) * 2.0F;

        Mesh::meshes[0].render(GL_TRIANGLES, true);
    }

    Mesh::meshes[1].render(GL_POINTS, false);
}
