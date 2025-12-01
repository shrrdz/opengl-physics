#include "material.h"
#include "observer.h"
#include "render.h"
#include "light.h"

Material::Material(const gla::vec3 &color, bool fog, bool textured, bool fullbright, std::shared_ptr<Shader> shader, std::shared_ptr<Shader> shader_instanced) noexcept
    : shader(std::move(shader))
    , shader_instanced(std::move(shader_instanced))
    , color(color)
    , fog(fog)
    , textured(textured)
    , fullbright(fullbright)
{ }

void Material::apply(const gla::mat4x4 &model, bool depth_pass, bool instanced) const
{
    const std::shared_ptr<Shader> &shader_color = instanced ? shader_instanced : shader;
    const std::shared_ptr<Shader> &shader_depth = instanced ? Render::shaders.at("depth_instanced") : Render::shaders.at("depth");

    if (depth_pass)
    {
        shader_depth->use();

        if (!instanced)
        {
            shader_depth->set("model", model);
        }

        shader_depth->set("view_light", Light::view());
        shader_depth->set("projection_light", Light::projection());
    }
    else
    {
        shader_color->use();

        shader_color->set("model", model);
        shader_color->set("view", Observer::view.view());
        shader_color->set("projection", Observer::view.projection());

        shader_color->set("view_light", Light::view());
        shader_color->set("projection_light", Light::projection());

        shader_color->set("color", color);

        shader_color->set("fog", fog);
        shader_color->set("textured", textured);
        shader_color->set("fullbright", fullbright);
    }
}

const std::shared_ptr<Material> &Material::missing()
{
    return Render::materials.at("missing");
}
