#include "render.h"
#include "mesh.h"
#include "model.h"

void Render::initialize()
{
    shader.load("standard");

    Mesh bunny = Mesh(Model("bunny.obj").vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1));
}

void Render::render()
{
    for (Mesh &mesh : Mesh::meshes)
    {
        mesh.render();
    }

    Mesh::meshes[0].rotation.y += 40 * Tick::delta;
}
