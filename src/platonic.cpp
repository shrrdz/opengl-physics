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
