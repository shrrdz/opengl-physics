#pragma once

#ifndef __SHADER_H__
#define __SHADER_H__

#include "def.h"

class Shader
{
public:
    Shader(const std::filesystem::path &vertex_shader, const std::filesystem::path &fragment_shader);

    void use() const noexcept;

    void set(std::string_view name, bool value) const;
    void set(std::string_view name, int value) const;
    void set(std::string_view name, float value) const;

    void set(std::string_view name, const gla::vec2 &vector) const;
    void set(std::string_view name, const gla::vec3 &vector) const;
    void set(std::string_view name, const gla::vec4 &vector) const;

    void set(std::string_view name, const gla::mat2x2 &matrix) const;
    void set(std::string_view name, const gla::mat3x3 &matrix) const;
    void set(std::string_view name, const gla::mat4x4 &matrix) const;

private:
    unsigned int id;

    mutable std::unordered_map<std::string, int> uniforms;

    [[nodiscard]] int get_uniform_location(std::string_view name) const;
};

#endif // __SHADER_H__
