#pragma once

#include "def.h"

class Shader
{
public:
    Shader();

    void load(const std::string &path);

private:
    unsigned int id;
};
