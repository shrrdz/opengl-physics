#include "container.h"

Container::Container(const gla::vec3 &position, const gla::vec3 &scale)
    : position(position)
    , scale(scale)
{ }

Container::Container(const gla::vec3 &position, float radius)
    : position(position)
    , scale(static_cast<gla::vec3>(radius) * 2.0F)
    , radius(radius)
{ }

Cube::Cube(const gla::vec3 &position, const gla::vec3 &scale)
    : Container(position, scale)
{ }

void Cube::apply(Particle &particle) const
{
    if (particle.fixed)
    {
        return;
    }

    const gla::vec3 half_scale = scale * 0.5F;

    // x-axis check
    if (particle.current_position.x - particle.radius < position.x - half_scale.x)
    {
        particle.current_position.x = position.x - half_scale.x + particle.radius;
    }
    else if (particle.current_position.x + particle.radius > position.x + half_scale.x)
    {
        particle.current_position.x = position.x + half_scale.x - particle.radius;
    }

    // y-axis check
    if (particle.current_position.y - particle.radius < position.y - half_scale.y)
    {
        particle.current_position.y = position.y - half_scale.y + particle.radius;
    }
    else if (particle.current_position.y + particle.radius > position.y + half_scale.y)
    {
        particle.current_position.y = position.y + half_scale.y - particle.radius;
    }

    // z-axis check
    if (particle.current_position.z - particle.radius < position.z - half_scale.z)
    {
        particle.current_position.z = position.z - half_scale.z + particle.radius;
    }
    else if (particle.current_position.z + particle.radius > position.z + half_scale.z)
    {
        particle.current_position.z = position.z + half_scale.z - particle.radius;
    }
}

Sphere::Sphere(const gla::vec3 &position, float radius)
    : Container(position, radius)
{ }

void Sphere::apply(Particle &particle) const
{
    if (particle.fixed)
    {
        return;
    }

    const gla::vec3 delta = particle.current_position - position;

    const float distance = delta.length();
    const float radii_difference = radius - particle.radius;

    if (distance > radii_difference)
    {
        particle.current_position = position + (delta * radii_difference) / distance;
    }
}
