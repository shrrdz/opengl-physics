#include "view.h"

View::View()
{
    position = gla::vec3(0, 0.1F, 3);
    rotation = gla::vec3(0, 0, 0);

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
    return gla::perspective(FOV, ASPECT_RATIO, NEAR, FAR);
}
