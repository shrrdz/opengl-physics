#pragma once

#include "def.h"

namespace Platonic
{
    struct Tetrahedron
    {
        static std::vector<gla::vec3> vertices;
        static std::vector<Constraint> edges(std::vector<Particle> &particles);
    };

    struct Octahedron
    {
        static std::vector<gla::vec3> vertices;
        static std::vector<Constraint> edges(std::vector<Particle> &particles);
    };
}
