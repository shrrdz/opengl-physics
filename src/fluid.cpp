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
    for ([[maybe_unused]] auto i{0uz}; i < particle_count; i++)
    {
        particles.emplace_back(new Particle(gla::vec3(gla::random(-8.0F, 8.0F), gla::random(-4.0F, 4.0F), gla::random(-8.0F, 8.0F)), 0.25F, true, false, true));
    }
}

void Fluid::run()
{
    Spatial::create(particles, smoothing_radius);

    for (const auto &particle : particles)
    {
        particle->density = density(particle->predicted_position);
    }

    for (const auto &particle : particles)
    {
        const std::pair<gla::vec3, gla::vec3> pressure_and_viscosity = forces(*particle);

        // Navier-Stokes momentum equation (excluding the external forces)
        particle->velocity += ((pressure_and_viscosity.first + pressure_and_viscosity.second * viscosity) / particle->density) * Tick::fixed_delta;
    }
}

float Fluid::density(const gla::vec3 &coordinates)
{
    float density = 0.0F;

    for (const auto &neighboring_particle : Spatial::query(coordinates))
    {
        const float squared_distance = (coordinates - neighboring_particle->predicted_position).squared_length();

        if (squared_distance > smoothing_radius * smoothing_radius)
        {
            continue;
        }

        density += smoothing_kernel_value(squared_distance, smoothing_radius) * neighboring_particle->mass;
    }

    return density;
}

float Fluid::pressure(float density) noexcept
{
    return pressure_coefficient * (density - rest_density);
}

std::pair<gla::vec3, gla::vec3> Fluid::forces(const Particle &particle)
{
    gla::vec3 pressure_force = gla::vec3::zero(), viscosity_force = gla::vec3::zero();

    for (const auto &neighboring_particle : Spatial::query(particle.predicted_position))
    {
        const gla::vec3 delta = particle.predicted_position - neighboring_particle->predicted_position;

        const float squared_distance = delta.squared_length();

        if (squared_distance > smoothing_radius * smoothing_radius || squared_distance <= 0.0F)
        {
            continue;
        }

        const float distance = std::sqrt(squared_distance);
        const float shared_pressure = (pressure(particle.density) + pressure(neighboring_particle->density)) * 0.5F;

        const gla::vec3 direction = delta / distance;

        pressure_force -= direction * smoothing_kernel_gradient(distance, smoothing_radius) * neighboring_particle->mass * shared_pressure / neighboring_particle->density;
        viscosity_force += smoothing_kernel_laplacian(distance, smoothing_radius) * neighboring_particle->mass * (neighboring_particle->velocity - particle.velocity) / neighboring_particle->density;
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
