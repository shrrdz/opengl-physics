#pragma once

#include "def.h"

namespace Platonic
{
    struct Tetrahedron
    {
        static std::array<gla::vec3, 4> vertices;
        static std::array<std::pair<unsigned int, unsigned int>, 6> edges;
    };

    struct Octahedron
    {
        static std::array<gla::vec3, 6> vertices;
        static std::array<std::pair<unsigned int, unsigned int>, 12> edges;
    };
}
