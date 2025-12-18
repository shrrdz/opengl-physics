#pragma once

#ifndef __PHYSICS_H__
#define __PHYSICS_H__

#include "def.h"
#include "cloth.h"
#include "fluid.h"
#include "platonic.h"
#include "container.h"

class Physics
{
public:
    static inline std::unique_ptr<Container> container;

    static inline std::vector<Particle *> particles;
    static inline std::vector<Constraint *> constraints;

    static inline std::vector<std::unique_ptr<Cloth>> cloths;
    static inline std::vector<std::unique_ptr<Fluid>> fluids;

    static void initialize();
    static void update();

private:
    static inline std::size_t capacity;

    static inline std::size_t constraint_iterations;

    static void add_burst(std::size_t batch_size);

    template <Platonic::Solid T>
    static void add_solid();

    static void add_cloth(Grid &&grid, const Transform &transform = Transform(), float constraint_compliance = 0.0F);

    static void add_fluid(std::size_t particle_count, float smoothing_radius, float pressure_coefficient, float rest_density, float viscosity);

    static void apply_gravity(Particle &particle) noexcept;

    static void integrate_euler(Particle &particle) noexcept;
    static void integrate_verlet(Particle &particle) noexcept;
    static void integrate_runge_kutta(Particle &particle) noexcept;

    static void solve_constraint(Constraint &constraint) noexcept;

    static void process_collision(Particle &p0, Particle &p1) noexcept;

    static void destroy_cloth(Cloth *cloth);
    static void destroy_fluid(Fluid *fluid);
    static void destroy_particle(Particle *particle);
    static void destroy_constraint(Constraint *constraint);
};

#endif // __PHYSICS_H__
