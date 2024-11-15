#include "platonic.h"

std::vector<gla::vec3> Platonic::Tetrahedron::vertices
{
    {  1,  1,  1 },
    {  1, -1, -1 },
    { -1,  1, -1 },
    { -1, -1,  1 },
};

std::vector<Constraint> Platonic::Tetrahedron::edges(std::vector<Particle> &particles)
{
    return
    {
        { &particles[0], &particles[1] },
        { &particles[0], &particles[2] },
        { &particles[0], &particles[3] },
        { &particles[1], &particles[2] },
        { &particles[1], &particles[3] },
        { &particles[2], &particles[3] },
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

std::vector<Constraint> Platonic::Octahedron::edges(std::vector<Particle> &particles)
{
    return
    {
        { &particles[0], &particles[2] },
        { &particles[0], &particles[3] },
        { &particles[0], &particles[4] },
        { &particles[0], &particles[5] },

        { &particles[1], &particles[2] },
        { &particles[1], &particles[3] },
        { &particles[1], &particles[4] },
        { &particles[1], &particles[5] },

        { &particles[2], &particles[4] },
        { &particles[2], &particles[5] },

        { &particles[3], &particles[4] },
        { &particles[3], &particles[5] },
    };
}
