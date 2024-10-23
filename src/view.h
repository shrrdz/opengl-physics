#pragma once

#include "def.h"

class View
{
public:
    View();

    bool initial = true;

    gla::vec2 last;

    gla::vec3 position, rotation;
    gla::vec3 forward, up, right;

    void look(float pitch, float yaw);

    gla::mat4x4 view() const;
    gla::mat4x4 projection() const;

private:
    void orientate();
};
