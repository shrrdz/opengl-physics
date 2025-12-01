#pragma once

#ifndef __VIEW_H__
#define __VIEW_H__

#include "def.h"

class View
{
public:
    View() noexcept;

    bool initial = true;

    gla::vec2 last;

    gla::vec3 position, rotation;
    gla::vec3 forward, up, right;

    void look(float pitch, float yaw) noexcept;

    [[nodiscard]] gla::mat4x4 view() const noexcept;
    [[nodiscard]] gla::mat4x4 projection() const noexcept;

private:
    void orientate() noexcept;

    // fov scaled between different aspect ratios
    [[nodiscard]] float fov_scaled(float fov_degrees, float aspect_ratio) const noexcept;
};

#endif // __VIEW_H__
