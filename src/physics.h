#pragma once

#include "def.h"

class Physics
{
public:
    static inline unsigned int count, active;

    static inline std::vector<Object> objects;

    static void initialize();
    static void update();

    static void apply_gravity();

    static void apply_collision();
    static void process_collision(Object &o0, Object &o1);

    static void apply_cube_container(gla::vec3 &cube_center, gla::vec3 &cube_scale);
    static void apply_sphere_container(gla::vec3 &sphere_center, float sphere_radius);
};
