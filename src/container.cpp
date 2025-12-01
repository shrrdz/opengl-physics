#include "container.h"

Container::Container(const gla::vec3 &position, const gla::vec3 &scale) noexcept
    : position(position)
    , scale(scale)
{ }

Container::Container(const gla::vec3 &position, float radius) noexcept
    : position(position)
    , scale(static_cast<gla::vec3>(radius) * 2.0F)
    , radius(radius)
{ }

Cube::Cube(const gla::vec3 &position, const gla::vec3 &scale) noexcept
    : Container(position, scale)
{ }

void Cube::apply(Particle &particle) const noexcept
{
    if (particle.fixed)
    {
        return;
    }

    const float restitution = 0.25F;

    // particle's position relative to the cube's center
    const gla::vec3 local = particle.current_position - position;

    const gla::vec3 half_scale = scale * 0.5F;

    // x-axis check
    if (std::abs(local.x) + particle.radius > half_scale.x)
    {
        particle.current_position.x = position.x + std::copysign(half_scale.x - particle.radius, local.x);
        particle.velocity.x *= -restitution;

        particle.previous_position.x = particle.current_position.x - particle.velocity.x * Tick::fixed_delta;
    }

    // y-axis check
    if (std::abs(local.y) + particle.radius > half_scale.y)
    {
        particle.current_position.y = position.y + std::copysign(half_scale.y - particle.radius, local.y);
        particle.velocity.y *= -restitution;

        particle.previous_position.y = particle.current_position.y - particle.velocity.y * Tick::fixed_delta;
    }

    // z-axis check
    if (std::abs(local.z) + particle.radius > half_scale.z)
    {
        particle.current_position.z = position.z + std::copysign(half_scale.z - particle.radius, local.z);
        particle.velocity.z *= -restitution;

        particle.previous_position.z = particle.current_position.z - particle.velocity.z * Tick::fixed_delta;
    }
}

Sphere::Sphere(const gla::vec3 &position, float radius) noexcept
    : Container(position, radius)
{ }

void Sphere::apply(Particle &particle) const noexcept
{
    if (particle.fixed)
    {
        return;
    }

    const gla::vec3 delta = particle.current_position - position;

    const float squared_distance = delta.squared_length();
    const float radii_difference = radius - particle.radius;

    if (squared_distance > radii_difference * radii_difference)
    {
        particle.current_position = position + (delta * radii_difference) / std::sqrt(squared_distance);
    }
}
