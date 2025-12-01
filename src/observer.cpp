#include "observer.h"

void Observer::update() noexcept
{
    direction = transform_direction(input);

    const float direction_length = direction.length();

    if (direction_length > 0.0F)
    {
        // normalize the direction vector to prevent additional speed upon diagonal input
        direction /= direction_length;

        accelerate(direction, global::observer_speed, global::observer_acceleration);
    }

    // apply friction
    velocity = gla::lerp(velocity, gla::vec3::zero(), global::observer_friction * Tick::delta);

    translate(velocity * Tick::delta);
}

void Observer::translate(const gla::vec3 &motion) noexcept
{
    view.position += motion;
}

void Observer::accelerate(const gla::vec3 &desired_direction, float desired_speed, float acceleration) noexcept
{
    const float actual_speed = gla::vec3::dot(velocity, desired_direction);
    const float add_speed = desired_speed - actual_speed;

    if (add_speed <= 0.0F)
    {
        return;
    }

    float acceleration_speed = acceleration * desired_speed * Tick::delta;

    if (acceleration_speed > add_speed)
    {
        acceleration_speed = add_speed;
    }

    velocity += desired_direction * acceleration_speed;
}

gla::vec3 Observer::transform_direction(const gla::vec3 &vector) noexcept
{
    const gla::vec3 forward = vector.z * gla::vec3::cross(view.right, view.up);
    const gla::vec3 right = vector.x * view.right;
    const gla::vec3 up = vector.y * view.up;

    return forward + right + up;
}
