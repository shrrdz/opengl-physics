#pragma once

#include "def.h"

class Model
{
public:
    Model(const std::string &path);

    std::vector<Vertex> vertices;

private:
    std::vector<gla::vec3> positions;
    std::vector<gla::vec3> normals;
    std::vector<gla::vec2> uvs;

    struct Face
    {
        unsigned int v1, v2, v3;
        unsigned int t1, t2, t3;
        unsigned int n1, n2, n3;
    };

    void process(const Face &face);
};
