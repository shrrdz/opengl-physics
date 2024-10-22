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
        unsigned int t1, t2, t3;
        unsigned int n1, n2, n3;
    };

    void process(const Face &face, const std::vector<gla::vec3> &positions, const std::vector<gla::vec3> &normals, const std::vector<gla::vec2> &uvs);
};
