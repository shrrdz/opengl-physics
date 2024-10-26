#pragma once

#include "def.h"

class Physics
{
public:
    static inline Object object;

    static void initialize();

    static void apply_gravity();

    static void apply_sphere_container(gla::vec3 &sphere_center, float sphere_radius);
};
