#pragma once

#ifndef __GRID_H__
#define __GRID_H__

#include "def.h"

class Grid
{
public:
    Grid(std::size_t width, std::size_t height, float spacing);

    std::size_t width, height;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

#endif // __GRID_H__
