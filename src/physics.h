#pragma once

#include "def.h"

class Physics
{
public:
    static inline bool delayed;

    static inline std::size_t capacity, count, active;

    static inline float container_radius;

    static inline gla::vec3 container_position, container_scale;

    static inline std::vector<Particle> particles;
    static inline std::vector<Constraint> constraints;

    static void initialize();
    static void update();

private:
    static inline bool initial = true;

    static void add_burst(std::size_t batch_size);

    template <typename T>
    static void add_solid();

    static void apply_gravity(Particle &particle);

    static void integrate(Particle &particle);

    static void solve_constraint(const Constraint &constraint);

    static void process_collision(Particle &p0, Particle &p1);

    static void apply_cube_container(Particle &particle, const gla::vec3 &cube_center, const gla::vec3 &cube_scale);
    static void apply_sphere_container(Particle &particle, const gla::vec3 &sphere_center, float sphere_radius);
};
