#pragma once

#ifndef __VIEW_H__
#define __VIEW_H__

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

    [[nodiscard]] gla::mat4x4 view() const;
    [[nodiscard]] gla::mat4x4 projection() const;

private:
    void orientate();

    // fov scaled between different aspect ratios
    [[nodiscard]] float fov_scaled(float fov_degrees, float aspect_ratio) const;
};

#endif // __VIEW_H__
