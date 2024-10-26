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

    Physics::initialize();
}

void Render::render()
{
    Light::englighten();

    Physics::apply_gravity();

    Mesh::meshes[0].position = Physics::object.position;
    Mesh::meshes[0].scale = static_cast<gla::vec3>(Physics::object.radius) * 2.0F;

    Mesh::meshes[0].render(GL_TRIANGLES);
}
