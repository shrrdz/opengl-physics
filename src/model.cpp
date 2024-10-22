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
    gla::vec3 normal;
    gla::vec2 uv;

    Face face;

    std::vector<gla::vec3> positions;
    std::vector<gla::vec3> normals;
    std::vector<gla::vec2> uvs;

    while (stream >> line)
    {
        if (line == "v")
        {
            stream >> position.x >> position.y >> position.z;

            positions.push_back(position);
        }
        else if (line == "vn")
        {
            stream >> normal.x >> normal.y >> normal.z;

            normals.push_back(normal);
        }
        else if (line == "vt")
        {
            stream >> uv.x >> uv.y;

            uvs.push_back(uv);
        }
        else if (line == "f")
        {
            if (!normals.empty() && !uvs.empty())
            {
                // f v1/t1/n1 v2/t2/n2 v3/t3/n3
                stream >> face.v1; stream.ignore(); stream >> face.t1; stream.ignore(); stream >> face.n1;
                stream >> face.v2; stream.ignore(); stream >> face.t2; stream.ignore(); stream >> face.n2;
                stream >> face.v3; stream.ignore(); stream >> face.t3; stream.ignore(); stream >> face.n3;

                process(face, positions, normals, uvs);
            }
            else if (!normals.empty())
            {
                // f v1//n1 v2//n2 v3//n3
                stream >> face.v1; stream.ignore(2); stream >> face.n1;
                stream >> face.v2; stream.ignore(2); stream >> face.n2;
                stream >> face.v3; stream.ignore(2); stream >> face.n3;

                process(face, positions, normals, uvs);
            }
            else if (!uvs.empty())
            {
                // f v1/t1 v2/t2 v3/t3
                stream >> face.v1; stream.ignore(); stream >> face.t1;
                stream >> face.v2; stream.ignore(); stream >> face.t2;
                stream >> face.v3; stream.ignore(); stream >> face.t3;

                process(face, positions, normals, uvs);
            }
            else
            {
                // f v1 v2 v3
                stream >> face.v1 >> face.v2 >> face.v3;

                process(face, positions, normals, uvs);
            }
        }
    }

    stream.close();
}

void Model::process(const Face &face, const std::vector<gla::vec3> &positions, const std::vector<gla::vec3> &normals, const std::vector<gla::vec2> &uvs)
{
    std::array<Vertex, 3> triangle =
    {{
        { positions[face.v1 - 1], normals.empty() ? gla::vec3::zero() : normals[face.n1 - 1], uvs.empty() ? gla::vec2::zero() : uvs[face.t1 - 1] },
        { positions[face.v2 - 1], normals.empty() ? gla::vec3::zero() : normals[face.n2 - 1], uvs.empty() ? gla::vec2::zero() : uvs[face.t2 - 1] },
        { positions[face.v3 - 1], normals.empty() ? gla::vec3::zero() : normals[face.n3 - 1], uvs.empty() ? gla::vec2::zero() : uvs[face.t3 - 1] },
    }};

    vertices.insert(vertices.end(), triangle.begin(), triangle.end());
}
