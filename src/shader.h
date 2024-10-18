#pragma once

#include "def.h"

class Shader
{
public:
    Shader();

    void load(const std::string &path);

    void use() const;

    void set(const char *name, const bool value) const;
    void set(const char *name, const int value) const;
    void set(const char *name, const float value) const;

    void set(const char *name, const gla::vec2 &vector) const;
    void set(const char *name, const gla::vec3 &vector) const;
    void set(const char *name, const gla::vec4 &vector) const;

    void set(const char *name, const gla::mat2x2 &matrix) const;
    void set(const char *name, const gla::mat3x3 &matrix) const;
    void set(const char *name, const gla::mat4x4 &matrix) const;

private:
    unsigned int id;
};
