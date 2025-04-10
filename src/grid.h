#pragma once

#include "def.h"

class Grid
{
public:
    Grid(std::size_t width, std::size_t height, float spacing);

    std::size_t width, height;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};
