#pragma once

#include "def.h"

class Fluid
{
public:
    Fluid(std::size_t particle_count, float smoothing_radius, float pressure_coefficient, float rest_density);

    float smoothing_radius;
    float pressure_coefficient;
    float rest_density;

    std::vector<Particle *> particles;

    void initialize(std::size_t particle_count);
    void run();

    [[nodiscard]] float density(const gla::vec3 &coordinates);
    [[nodiscard]] float pressure(float density);

    [[nodiscard]] gla::vec3 pressure_force(const Particle &particle);

    // value of: W = (315 / 64πh^9) * (h^2 - r^2)^3
    [[nodiscard]] static float smoothing_kernel_value(float squared_distance, float radius);

    // gradient (first derivative) of: W = (15 / πh^6) * (h - r)^3
    [[nodiscard]] static float smoothing_kernel_gradient(float distance, float radius);
};
