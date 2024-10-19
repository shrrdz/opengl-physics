#include "render.h"
#include "mesh.h"

void Render::initialize()
{
    std::vector<Vertex> vertices =
    {
        { gla::vec3(-0.75F,      0, 0) },
        { gla::vec3(     0,  0.75F, 0) },
        { gla::vec3( 0.75F, -0.75F, 0) },
    };

    shader.load("standard");

    Mesh triangle = Mesh(vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1));
}

void Render::render()
{
    for (Mesh &mesh : Mesh::meshes)
    {
        mesh.render();
    }
}
