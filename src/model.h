#pragma once

#ifndef __MODEL_H__
#define __MODEL_H__

#include "def.h"

class Model
{
public:
    Model(const std::filesystem::path &path);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

private:
    std::vector<gla::vec3> positions;
    std::vector<gla::vec3> normals;
    std::vector<gla::vec2> uvs;

    struct Face
    {
        std::size_t v1, v2, v3;
        std::size_t t1, t2, t3;
        std::size_t n1, n2, n3;
    };

    void process(const Face &face);
};

#endif // __MODEL_H__
