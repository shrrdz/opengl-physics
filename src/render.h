#pragma once

#include "mesh.h"
#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

private:
    static inline std::unordered_map<std::string, std::shared_ptr<Shader>> shaders;
    static inline std::unordered_map<std::string, std::shared_ptr<Material>> materials;

    static inline std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;

    static void render_first_pass();
    static void render_second_pass();

    static void render_container();
    static void render_particles();
    static void render_constraints();
};
