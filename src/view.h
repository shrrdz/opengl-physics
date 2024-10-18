#pragma once

#include "def.h"

class View
{
public:
    View();

    gla::vec3 position, rotation;
    gla::vec3 forward, up, right;

    gla::mat4x4 view() const;
    gla::mat4x4 projection() const;

private:
    void orientate();
};
