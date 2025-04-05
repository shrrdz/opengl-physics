#include "material.h"
#include "observer.h"
#include "render.h"
#include "light.h"

Material::Material(const gla::vec3 &color, bool fog, bool textured, bool fullbright, std::shared_ptr<Shader> shader)
{
    this->color = color;

    this->fog = fog;
    this->textured = textured;
    this->fullbright = fullbright;

    this->shader = std::move(shader);
}

void Material::apply(const gla::mat4x4 &model, bool depth_pass) const
{
    const std::shared_ptr<Shader> &shader_depth = Render::shaders.at("depth");

    if (depth_pass)
    {
        shader_depth->use();

        shader_depth->set("model", model);

        shader_depth->set("view_light", Light::view());
        shader_depth->set("projection_light", Light::projection());
    }
    else
    {
        shader->use();

        shader->set("model", model);
        shader->set("view", Observer::view.view());
        shader->set("projection", Observer::view.projection());

        shader->set("view_light", Light::view());
        shader->set("projection_light", Light::projection());

        shader->set("color", color);

        shader->set("fog", fog);
        shader->set("textured", textured);
        shader->set("fullbright", fullbright);
    }
}
