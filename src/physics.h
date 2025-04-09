#pragma once

#include "def.h"
#include "container.h"

class Physics
{
public:
    static inline std::unique_ptr<Container> container;

    static inline std::vector<Particle *> particles;
    static inline std::vector<Constraint *> constraints;

    static void initialize();
    static void update();

private:
    static inline std::size_t capacity;

    static void add_burst(std::size_t batch_size);

    template <typename T>
    static void add_solid();

    static void apply_gravity(Particle &particle);

    static void integrate(Particle &particle);

    static void solve_constraint(const Constraint &constraint);

    static void process_collision(Particle &p0, Particle &p1);

    static void destroy_particle(Particle *particle);
    static void destroy_constraint(Constraint *constraint);
};
