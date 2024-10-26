#include "render.h"
#include "mesh.h"
#include "model.h"
#include "light.h"

void Render::initialize()
{
    shader.load("phong");

    Light::shader = shader;

    Mesh bunny = Mesh(Model("bunny.obj").vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1));
}

void Render::render()
{
    Light::englighten();

    for (Mesh &mesh : Mesh::meshes)
    {
        mesh.render(GL_TRIANGLES);
    }

    Mesh::meshes[0].rotation.y += 40 * Tick::delta;
}
