#pragma once

#include "shader.h"
#include "view.h"

class Render
{
public:
    static inline View view;

    static void initialize();
    static void render();

private:
    static inline Shader shader;
};
