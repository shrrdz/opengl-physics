#include "platonic.h"

std::vector<gla::vec3> Platonic::Tetrahedron::vertices
{
    {  1,  1,  1 },
    {  1, -1, -1 },
    { -1,  1, -1 },
    { -1, -1,  1 },
};

std::vector<Constraint> Platonic::Tetrahedron::edges(std::vector<Object> &objects)
{
    return
    {
        { &objects[0], &objects[1] },
        { &objects[0], &objects[2] },
        { &objects[0], &objects[3] },
        { &objects[1], &objects[2] },
        { &objects[1], &objects[3] },
        { &objects[2], &objects[3] },
    };
}

std::vector<gla::vec3> Platonic::Octahedron::vertices
{
    { 0, 0,  1 },
    { 0, 0, -1 },

    { 0,  1, 0 },
    { 0, -1, 0 },

    {  1, 0, 0 },
    { -1, 0, 0 },
};

std::vector<Constraint> Platonic::Octahedron::edges(std::vector<Object> &objects)
{
    return
    {
        { &objects[0], &objects[2] },
        { &objects[0], &objects[3] },
        { &objects[0], &objects[4] },
        { &objects[0], &objects[5] },

        { &objects[1], &objects[2] },
        { &objects[1], &objects[3] },
        { &objects[1], &objects[4] },
        { &objects[1], &objects[5] },

        { &objects[2], &objects[4] },
        { &objects[2], &objects[5] },

        { &objects[3], &objects[4] },
        { &objects[3], &objects[5] },
    };
}
