#include "model.h"

// note: all faces must be triangulated beforehand
Model::Model(const std::string &path)
{
    std::ifstream stream("assets/" + path);

    if (!stream)
    {
        std::cout << "error: failed to load .obj file '" << path << "'" << std::endl;

        return;
    }

    std::string line;

    gla::vec3 position;

    Face face;

    std::vector<gla::vec3> positions;

    while (stream >> line)
    {
        if (line == "v")
        {
            stream >> position.x >> position.y >> position.z;

            positions.push_back(position);
        }
        else if (line == "vn")
        {
            // TODO: normals
        }
        else if (line == "vt")
        {
            // TODO: texture coordinates
        }
        else if (line == "f")
        {
            stream >> face.v1;
            stream >> face.v2;
            stream >> face.v3;

            process(face.v1, positions);
            process(face.v2, positions);
            process(face.v3, positions);
        }
    }

    stream.close();
}

void Model::process(unsigned int v, std::vector<gla::vec3> &positions)
{
    Vertex vertex = Vertex(positions[v - 1]);

    vertices.push_back(vertex);
}
