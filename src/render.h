#pragma once

#ifndef __RENDER_H__
#define __RENDER_H__

#include "mesh.h"
#include "shader.h"

class Render
{
public:
    static void initialize();
    static void render();

    static inline std::unordered_map<std::string, std::shared_ptr<Shader>> shaders;
    static inline std::unordered_map<std::string, std::shared_ptr<Material>> materials;

private:
    static inline std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;

    static void render_first_pass();
    static void render_second_pass();

    static void render_all(bool depth_pass);
    static void render_cloths(bool depth_bass);
    static void render_container(bool depth_pass);
    static void render_particles(bool depth_pass);
    static void render_constraints(bool depth_pass);
};

#endif // __RENDER_H__
