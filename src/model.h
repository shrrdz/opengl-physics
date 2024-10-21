#pragma once

#include "def.h"

class Model
{
public:
    Model(const std::string &path);

    std::vector<Vertex> vertices;

private:
    struct Face
    {
        unsigned int v1, v2, v3;
    };

    void process(unsigned int v, std::vector<gla::vec3> &positions);
};
