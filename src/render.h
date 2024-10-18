#pragma once

#include "shader.h"
#include "view.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline View view;
    static inline Shader shader;

    static inline unsigned int vao, vbo;
};
