#include "view.h"
#include "screen.h"

View::View()
    : position(gla::vec3(0, 5, 25))
    , rotation(gla::vec3(-15, 0, 0))
{
    orientate();
}

void View::look(float pitch, float yaw)
{
    rotation.x += pitch * SENSITIVITY;
    rotation.y += yaw * SENSITIVITY;

    const int full_rotation = 360;
    const int quarter_rotation = 90;

    // constrain the pitch (the epsilon value is being used to prevent gimbal lock)
    if (rotation.x >=  quarter_rotation - gla::epsilon<float>()) rotation.x =  quarter_rotation - gla::epsilon<float>();
    if (rotation.x <= -quarter_rotation + gla::epsilon<float>()) rotation.x = -quarter_rotation + gla::epsilon<float>();

    // constrain the yaw so it does not reach extreme values
    if (rotation.y >=  full_rotation) rotation.y = 0.0F;
    if (rotation.y <= -full_rotation) rotation.y = 0.0F;

    orientate();
}

void View::orientate()
{
    gla::vec3 front =
    {
        std::sin(gla::radians(rotation.y)) * std::cos(gla::radians(rotation.x)),
        std::sin(gla::radians(rotation.x)),
        -std::cos(gla::radians(rotation.y)) * std::cos(gla::radians(rotation.x))
    };

    forward = front.normalized();
    right = gla::vec3::cross(forward, gla::vec3::up()).normalized();
    up = gla::vec3::cross(right, forward).normalized();
}

gla::mat4x4 View::view() const
{
    return gla::view(position, position + forward, up);
}

gla::mat4x4 View::projection() const
{
    return gla::perspective(FOV, Screen::aspect_ratio(), NEAR, FAR);
}
