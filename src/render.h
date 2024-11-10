#pragma once

#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline Shader shader;

    static void render_objects();
    static void render_constraints();
};
