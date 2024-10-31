#pragma once

#include <array>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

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

#define MAX_OBJECTS     1000

struct Vertex
{
    gla::vec3 position;
    gla::vec3 normal;
    gla::vec2 uv;
};

struct Object
{
    gla::vec3 current_position;
    gla::vec3 previous_position;
    gla::vec3 acceleration;

    float radius;
};
