#pragma once

#include <span>
#include <array>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <iostream>
#include <functional>
#include <unordered_map>

#include <gl/glew.h>
#include <glfw/glfw3.h>

#include <gla/gla.hpp>
#include <gla/ext.hpp>

#include "tick.h"

#define TITLE           "gl_screen"

#define WIDTH           1024u
#define HEIGHT          768u

#define ASPECT_RATIO    static_cast<float>(WIDTH) / static_cast<float>(HEIGHT)

#define VSYNC           1

#define FOV             75.0F
#define SENSITIVITY     3.0F

#define NEAR            0.1F
#define FAR             1000.0F

#define GRAVITY         9.81F

#define COLOR_BASE      gla::vec3(0.2F, 0.4F, 0.6F)
#define COLOR_WHITE     gla::vec3(1.0F, 1.0F, 1.0F)
#define COLOR_BOUNDS    gla::vec3(0.0F, 1.0F, 1.0F)

struct Vertex
{
    gla::vec3 position;
    gla::vec3 normal;
    gla::vec2 uv;
};

struct Particle
{
    gla::vec3 current_position;
    gla::vec3 previous_position = current_position;
    gla::vec3 acceleration = gla::vec3::zero();

    float radius = 0.5F;

    bool fixed = false;
};

struct Constraint
{
    Particle *p0, *p1;

    float rest_length = 3.0F;
};
