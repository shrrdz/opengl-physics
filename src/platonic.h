#pragma once

#include "def.h"

namespace Platonic
{
    struct Tetrahedron
    {
        static inline float edge_length = 3.0F;

        static std::array<gla::vec3, 4> vertices;
        static std::array<std::pair<unsigned int, unsigned int>, 6> edges;
    };

    struct Octahedron
    {
        static inline float edge_length = 3.0F;

        static std::array<gla::vec3, 6> vertices;
        static std::array<std::pair<unsigned int, unsigned int>, 12> edges;
    };

    struct Icosahedron
    {
        static inline float edge_length = 3.0F;

        static std::array<gla::vec3, 12> vertices;
        static std::array<std::pair<unsigned int, unsigned int>, 30> edges;
    };
}
