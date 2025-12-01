#pragma once

#ifndef __DEF_H__
#define __DEF_H__

#include <span>
#include <array>
#include <vector>
#include <string>
#include <memory>
#include <ranges>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <functional>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>

#include <gl/glew.h>
#include <glfw/glfw3.h>

#include <gla/gla.hpp>
#include <gla/ext.hpp>

#include "tick.h"

#define TITLE           "gl_screen"

#define VSYNC           1

#define COLOR_BASE      gla::vec3(0.2F, 0.4F, 0.6F)
#define COLOR_WHITE     gla::vec3(1.0F, 1.0F, 1.0F)
#define COLOR_ERROR     gla::vec3(1.0F, 0.0F, 1.0F)
#define COLOR_BOUNDS    gla::vec3(0.0F, 1.0F, 1.0F)

namespace global
{
    inline float fov = 90.0F;
    inline float sensitivity = 3.0F;

    inline float near = 0.1F;
    inline float far = 1000.0F;

    inline float observer_speed = 10.0F;
    inline float observer_friction = 4.0F;
    inline float observer_acceleration = 4.0F;

    inline gla::vec3 gravity = gla::vec3(0.0F, 9.81F, 0.0F);
}

struct Vertex
{
    gla::vec3 position;
    gla::vec3 normal;
    gla::vec2 uv;
};

struct Transform
{
    gla::vec3 position = gla::vec3::zero();
    gla::vec3 rotation = gla::vec3::zero();
    gla::vec3 scale = gla::vec3(1, 1, 1);
};

struct Instance
{
    gla::vec3 position;
    gla::vec3 scale;
};

struct Particle
{
    gla::vec3 current_position = gla::vec3::zero();
    gla::vec3 previous_position = gla::vec3::zero();
    gla::vec3 predicted_position = gla::vec3::zero();
    gla::vec3 acceleration = gla::vec3::zero();
    gla::vec3 velocity = gla::vec3::zero();

    float mass = 1.0F;
    float radius = 0.5F;

    // fluid only
    float density = 0.0F;

    bool fluid = false;
    bool fixed = false;
    bool visible = true;

    constexpr Particle() noexcept = default;

    constexpr Particle(const gla::vec3 &position) noexcept
        : current_position(position)
        , previous_position(position)
    { }

    constexpr Particle(const gla::vec3 &position, float radius, bool fluid, bool fixed, bool visible) noexcept
        : current_position(position)
        , previous_position(position)
        , radius(radius)
        , fluid(fluid)
        , fixed(fixed)
        , visible(visible)
    { }
};

struct Constraint
{
    Particle *p0, *p1;

    float rest_length;

    // 0 = perfectly rigid, higher = softer spring
    float compliance;

    // Lagrange multiplier
    float lambda;

    bool visible;

    Constraint(Particle *p0, Particle *p1, float compliance, bool visible) noexcept
        : p0(p0)
        , p1(p1)
        , rest_length(gla::vec3::distance(p0->current_position, p1->current_position))
        , compliance(compliance)
        , lambda(0.0F)
        , visible(visible)
    { }

    Constraint(Particle *p0, Particle *p1, float rest_length, float compliance, bool visible) noexcept
        : p0(p0)
        , p1(p1)
        , rest_length(rest_length)
        , compliance(compliance)
        , lambda(0.0F)
        , visible(visible)
    { }
};

#endif // __DEF_H__
