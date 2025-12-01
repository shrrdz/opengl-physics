#pragma once

#ifndef __CONTAINER_H__
#define __CONTAINER_H__

#include "def.h"

class Container
{
public:
    Container(const gla::vec3 &position, const gla::vec3 &scale) noexcept;
    Container(const gla::vec3 &position, float radius) noexcept;

    gla::vec3 position = gla::vec3::zero();
    gla::vec3 scale = gla::vec3(1, 1, 1);

    virtual void apply(Particle &particle) const noexcept = 0;

protected:
    float radius = 1.0F;
};

struct Cube : public Container
{
    Cube(const gla::vec3 &position, const gla::vec3 &scale) noexcept;

    void apply(Particle &particle) const noexcept final override;
};

struct Sphere : public Container
{
    Sphere(const gla::vec3 &position, float radius) noexcept;

    void apply(Particle &particle) const noexcept final override;
};

#endif // __CONTAINER_H__
