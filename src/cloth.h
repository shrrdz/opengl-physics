#pragma once

#ifndef __CLOTH_H__
#define __CLOTH_H__

#include "def.h"
#include "mesh.h"

class Cloth
{
public:
    Cloth(Grid &&grid, const Transform &transform = Transform(), float constraint_compliance = 0.0F);

    std::unique_ptr<Grid> grid;
    std::unique_ptr<Mesh> mesh;

    std::vector<Particle *> particles;
    std::vector<Constraint *> constraints;

    void render(GLenum mode, bool fill, bool depth_pass);

private:
    void initialize(float compliance);
};

#endif // __CLOTH_H__
