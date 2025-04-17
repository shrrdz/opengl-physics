#pragma once

#include "def.h"
#include "mesh.h"

class Cloth
{
public:
    Cloth(Grid &&grid, const Transform &transform = Transform());

    std::unique_ptr<Grid> grid;
    std::unique_ptr<Mesh> mesh;

    std::vector<Particle *> particles;
    std::vector<Constraint *> constraints;

    void render(GLenum mode, bool fill, bool depth_pass);

private:
    void initialize();
};
