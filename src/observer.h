#pragma once

#include "def.h"
#include "view.h"

#define OBSERVER_SPEED           10.0F
#define OBSERVER_FRICTION        4.0F
#define OBSERVER_ACCELERATION    4.0F

class Observer
{
public:
    static inline View view;

    static inline gla::vec3 input;

    static void update();

private:
    static inline gla::vec3 velocity;
    static inline gla::vec3 direction;

    static void accelerate(const gla::vec3 &desired_direction, float desired_speed, float acceleration);
    static void translate(const gla::vec3 &motion);

    // transforms the given vector from local space to world space
    [[nodiscard]] static gla::vec3 transform_direction(const gla::vec3 &vector);
};
