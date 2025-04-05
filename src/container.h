#pragma once

#include "def.h"

class Container
{
public:
    Container(const gla::vec3 &position, const gla::vec3 &scale);
    Container(const gla::vec3 &position, float radius);

    gla::vec3 position = gla::vec3::zero();
    gla::vec3 scale = gla::vec3(1, 1, 1);

    virtual void apply(Particle &particle) const = 0;

protected:
    float radius = 1.0F;
};

struct Cube : public Container
{
    Cube(const gla::vec3 &position, const gla::vec3 &scale);

    void apply(Particle &particle) const final override;
};

struct Sphere : public Container
{
    Sphere(const gla::vec3 &position, float radius);

    void apply(Particle &particle) const final override;
};
