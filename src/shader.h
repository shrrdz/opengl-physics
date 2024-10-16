#pragma once

#include "def.h"

class Shader
{
public:
    Shader();

    void load(const std::string &path);

    void use() const;

private:
    unsigned int id;
};
