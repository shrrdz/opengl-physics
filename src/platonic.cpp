#include "platonic.h"

std::array<gla::vec3, 4> Platonic::Tetrahedron::vertices =
{{
    {  1,  1,  1 },
    {  1, -1, -1 },
    { -1,  1, -1 },
    { -1, -1,  1 },
}};

std::array<std::pair<unsigned int, unsigned int>, 6> Platonic::Tetrahedron::edges =
{{
    { 0, 1 },
    { 0, 2 },
    { 0, 3 },
    { 1, 2 },
    { 1, 3 },
    { 2, 3 },
}};

std::array<gla::vec3, 6> Platonic::Octahedron::vertices =
{{
    { 0, 0,  1 },
    { 0, 0, -1 },

    { 0,  1, 0 },
    { 0, -1, 0 },

    {  1, 0, 0 },
    { -1, 0, 0 },
}};

std::array<std::pair<unsigned int, unsigned int>, 12> Platonic::Octahedron::edges =
{{
    { 0, 2 },
    { 0, 3 },
    { 0, 4 },
    { 0, 5 },
    { 1, 2 },
    { 1, 3 },
    { 1, 4 },
    { 1, 5 },
    { 2, 4 },
    { 2, 5 },
    { 3, 4 },
    { 3, 5 },
}};

std::array<gla::vec3, 12> Platonic::Icosahedron::vertices =
{{
    { 0,  1,  gla::phi<float>() },
    { 0,  1, -gla::phi<float>() },
    { 0, -1,  gla::phi<float>() },
    { 0, -1, -gla::phi<float>() },

    {  1,  gla::phi<float>(), 0 },
    {  1, -gla::phi<float>(), 0 },
    { -1,  gla::phi<float>(), 0 },
    { -1, -gla::phi<float>(), 0 },

    {  gla::phi<float>(), 0,  1 },
    {  gla::phi<float>(), 0, -1 },
    { -gla::phi<float>(), 0,  1 },
    { -gla::phi<float>(), 0, -1 },
}};

std::array<std::pair<unsigned int, unsigned int>, 30> Platonic::Icosahedron::edges =
{{
    {  0,  2 }, { 0,  4 }, { 0, 6 }, { 0,  8 }, { 0, 10 },
    {  1,  3 }, { 1,  4 }, { 1, 6 }, { 1,  9 }, { 1, 11 },
    {  2,  5 }, { 2,  7 }, { 2, 8 }, { 2, 10 },
    {  3,  5 }, { 3,  7 }, { 3, 9 }, { 3, 11 },
    {  4,  6 }, { 4,  8 }, { 4, 9 },
    {  5,  7 }, { 5,  8 }, { 5, 9 },
    {  6, 10 }, { 6, 11 },
    {  7, 10 }, { 7, 11 },
    {  8,  9 },
    { 10, 11 },
}};
