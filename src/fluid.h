#pragma once

#ifndef __FLUID_H__
#define __FLUID_H__

#include "def.h"

class Fluid
{
public:
    Fluid(std::size_t particle_count, float smoothing_radius, float pressure_coefficient, float rest_density, float viscosity);

    float smoothing_radius;
    float pressure_coefficient;
    float rest_density;
    float viscosity;

    std::vector<Particle *> particles;
    std::vector<float> densities;

    void initialize(std::size_t particle_count);
    void run();

    [[nodiscard]] float density(const gla::vec3 &coordinates);
    [[nodiscard]] float pressure(float density) noexcept;

    // pressure force and viscosity force
    [[nodiscard]] std::pair<gla::vec3, gla::vec3> forces(std::size_t index);

    // value of: W = (315 / 64πh^9) * (h^2 - r^2)^3
    [[nodiscard]] static float smoothing_kernel_value(float squared_distance, float radius) noexcept;

    // gradient (first derivative) of: W = (15 / πh^6) * (h - r)^3
    [[nodiscard]] static float smoothing_kernel_gradient(float distance, float radius) noexcept;

    // Laplacian (second derivative) of: W = (15 / 2πh^3) * (-r^3 / (2h^3) + r^2 / h^2 + h / 2r - 1)
    [[nodiscard]] static float smoothing_kernel_laplacian(float distance, float radius) noexcept;
};

#endif // __FLUID_H__
