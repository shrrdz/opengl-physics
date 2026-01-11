#include "fluid.h"
#include "spatial.h"

Fluid::Fluid(std::size_t particle_count, float smoothing_radius, float pressure_coefficient, float rest_density, float viscosity)
    : smoothing_radius(smoothing_radius)
    , pressure_coefficient(pressure_coefficient)
    , rest_density(rest_density)
    , viscosity(viscosity)
{
    initialize(particle_count);
}

void Fluid::initialize(std::size_t particle_count)
{
    densities.reserve(particle_count);

    for ([[maybe_unused]] auto i{0uz}; i < particle_count; i++)
    {
        particles.emplace_back(new Particle(gla::vec3(gla::random(-8.0F, 8.0F), gla::random(-4.0F, 4.0F), gla::random(-8.0F, 8.0F)), 0.25F, true, false, true));
    }
}

void Fluid::run()
{
    Spatial::create(particles, smoothing_radius);

    for (auto i{0uz}; i < particles.size(); i++)
    {
        densities[i] = density(particles[i]->predicted_position);
    }

    for (auto i{0uz}; i < particles.size(); i++)
    {
        const std::pair<gla::vec3, gla::vec3> pressure_and_viscosity = forces(i);

        // Navier-Stokes momentum equation (excluding the external forces)
        particles[i]->velocity += ((pressure_and_viscosity.first + pressure_and_viscosity.second * viscosity) / densities[i]) * Tick::fixed_delta;
    }
}

float Fluid::density(const gla::vec3 &coordinates)
{
    float density = 0.0F;

    for (std::size_t neighbor_index : Spatial::query(coordinates))
    {
        const float squared_distance = (coordinates - particles[neighbor_index]->predicted_position).squared_length();

        if (squared_distance > smoothing_radius * smoothing_radius)
        {
            continue;
        }

        density += smoothing_kernel_value(squared_distance, smoothing_radius) * particles[neighbor_index]->mass;
    }

    return density;
}

float Fluid::pressure(float density) noexcept
{
    return pressure_coefficient * (density - rest_density);
}

std::pair<gla::vec3, gla::vec3> Fluid::forces(std::size_t index)
{
    gla::vec3 pressure_force = gla::vec3::zero(), viscosity_force = gla::vec3::zero();

    for (std::size_t neighbor_index : Spatial::query(particles[index]->predicted_position))
    {
        const gla::vec3 delta = particles[index]->predicted_position - particles[neighbor_index]->predicted_position;

        const float squared_distance = delta.squared_length();

        if (squared_distance > smoothing_radius * smoothing_radius || squared_distance <= 0.0F)
        {
            continue;
        }

        const float distance = std::sqrt(squared_distance);
        const float shared_pressure = (pressure(densities[index]) + pressure(densities[neighbor_index])) * 0.5F;

        const gla::vec3 direction = delta / distance;

        pressure_force -= direction * smoothing_kernel_gradient(distance, smoothing_radius) * particles[neighbor_index]->mass * shared_pressure / densities[neighbor_index];
        viscosity_force += smoothing_kernel_laplacian(distance, smoothing_radius) * particles[neighbor_index]->mass * (particles[neighbor_index]->velocity - particles[index]->velocity) / densities[neighbor_index];
    }

    return std::make_pair(pressure_force, viscosity_force);
}

float Fluid::smoothing_kernel_value(float squared_distance, float radius) noexcept
{
    const float norm = 315.0F / (64.0F * gla::pi<float>() * std::pow(radius, 9.0F));

    return norm * std::pow((radius * radius - squared_distance), 3.0F);
}

float Fluid::smoothing_kernel_gradient(float distance, float radius) noexcept
{
    const float norm = 45.0F / (gla::pi<float>() * std::pow(radius, 6.0F));

    return -norm * (radius - distance) * (radius - distance);
}

float Fluid::smoothing_kernel_laplacian(float distance, float radius) noexcept
{
    const float norm = 45.0F / (gla::pi<float>() * std::pow(radius, 6.0F));

    return norm * (radius - distance);
}
