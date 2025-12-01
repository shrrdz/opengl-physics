#include "light.h"
#include "observer.h"

void Light::englighten(const Shader &shader)
{
    shader.use();

    shader.set("view_position", Observer::view.position);

    create_ambient(gla::vec3(0.5F, 0.5F, 0.5F), 0.8F, shader);
    create_directional(gla::vec3(-1, -1, -1), gla::vec3(1, 1, 1), 1, shader);
}

void Light::create_ambient(const gla::vec3 &color, float intensity, const Shader &shader)
{
    shader.set("ambient.color", color);
    shader.set("ambient.intensity", intensity);
}

void Light::create_directional(const gla::vec3 &direction, const gla::vec3 &color, float intensity, const Shader &shader)
{
    shader.set("directional.direction", direction);
    shader.set("directional.color", color);
    shader.set("directional.intensity", intensity);
}

gla::mat4x4 Light::view() noexcept
{
    return gla::view(gla::vec3(10, 10, 10), gla::vec3(0, 0, 0), gla::vec3::up());
}

gla::mat4x4 Light::projection() noexcept
{
    return gla::orthographic(-15.0F, 15.0F, -15.0F, 15.0F, 0.1F, 150.0F);
}
