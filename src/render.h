#pragma once

#include "mesh.h"
#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline Shader shader, shader_quad, shader_depth;

    static inline std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;
    static inline std::unordered_map<std::string, std::shared_ptr<Material>> materials;

    static void render_particles();
    static void render_constraints();
};
