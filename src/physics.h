#pragma once

#include "def.h"

class Physics
{
public:
    static inline bool delayed;

    static inline unsigned int capacity, count, active;

    static inline float container_radius;

    static inline gla::vec3 container_position, container_scale;

    static inline std::vector<Object> objects;
    static inline std::vector<Constraint> constraints;

    static void initialize();
    static void update();

    static void apply_gravity(Object &object);

    static void integrate(Object &object);

    static void solve_constraint(Constraint &constraint);

    static void process_collision(Object &o0, Object &o1);

    static void apply_cube_container(Object &object, gla::vec3 &cube_center, gla::vec3 &cube_scale);
    static void apply_sphere_container(Object &object, gla::vec3 &sphere_center, float sphere_radius);
};
