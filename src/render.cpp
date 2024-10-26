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

    Mesh container = Mesh(Model("sphere.obj").vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(16, 16, 16));

    Physics::initialize();
}

void Render::render()
{
    Light::englighten();

    Physics::apply_gravity();
    Physics::apply_sphere_container(Mesh::meshes[1].position, 8);

    Mesh::meshes[0].position = Physics::object.position;
    Mesh::meshes[0].scale = static_cast<gla::vec3>(Physics::object.radius) * 2.0F;

    Mesh::meshes[0].render(GL_TRIANGLES, true);
    Mesh::meshes[1].render(GL_TRIANGLES, false);
}
