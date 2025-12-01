#pragma once

#ifndef __OBSERVER_H__
#define __OBSERVER_H__

#include "def.h"
#include "view.h"

class Observer
{
public:
    static inline View view;

    static inline gla::vec3 input;

    static void update() noexcept;

private:
    static inline gla::vec3 velocity;
    static inline gla::vec3 direction;

    static void accelerate(const gla::vec3 &desired_direction, float desired_speed, float acceleration) noexcept;
    static void translate(const gla::vec3 &motion) noexcept;

    // transforms the given vector from local space to world space
    [[nodiscard]] static gla::vec3 transform_direction(const gla::vec3 &vector) noexcept;
};

#endif // __OBSERVER_H__
