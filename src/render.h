#pragma once

#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline Shader shader;

    static inline unsigned int vao, vbo;
};
