#pragma once

#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline Shader shader, shader_quad, shader_depth;

    static void render_particles(const Shader &shader);
    static void render_constraints(const Shader &shader);
};
