#include "render.h"
#include "model.h"
#include "light.h"
#include "physics.h"
#include "shadow.h"
#include "quad.h"

void Render::initialize()
{
    shaders.emplace("phong", std::make_shared<Shader>("phong.vert", "phong.frag"));
    shaders.emplace("quad", std::make_shared<Shader>("quad.vert", "quad.frag"));
    shaders.emplace("depth", std::make_shared<Shader>("depth.vert", "depth.frag"));

    Quad::initialize();
    Shadow::initialize();

    Quad::shader = shaders.at("quad");
    Light::shader = shaders.at("phong");
    Bounds::shader = shaders.at("phong");

    materials.emplace("depth", std::make_shared<Material>(shaders.at("depth")));
    materials.emplace("lit_color", std::make_shared<Material>(COLOR_BASE, false, false, shaders.at("phong")));
    materials.emplace("unlit_color", std::make_shared<Material>(COLOR_WHITE, false, true, shaders.at("phong")));
    materials.emplace("lit_texture", std::make_shared<Material>(COLOR_WHITE, true, false, shaders.at("phong")));

    meshes.emplace("particle", std::make_unique<Mesh>(Model("sphere.obj").vertices, materials.at("lit_color")));
    meshes.emplace("constraint", std::make_unique<Mesh>(Model("cylinder.obj").vertices, materials.at("lit_color")));
    meshes.emplace("container", std::make_unique<Mesh>(Model("cube.obj").vertices, materials.at("unlit_color"), Physics::container_position, gla::vec3(0, 0, 0), Physics::container_scale));
    meshes.emplace("floor", std::make_unique<Mesh>(Model("plane.obj").vertices, materials.at("lit_texture"), gla::vec3(0, -8, 0), gla::vec3(0, 0, 0), gla::vec3(100, 100, 100)));
    meshes.emplace("grid", std::make_unique<Mesh>(Grid(40, 40, 0.35F), materials.at("unlit_color"), gla::vec3(0, -3.5F, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1)));
}

void Render::render()
{
    render_first_pass();
    render_second_pass();
}

void Render::render_first_pass()
{
    glViewport(0, 0, Shadow::shadow_width, Shadow::shadow_height);

    glBindFramebuffer(GL_FRAMEBUFFER, Shadow::fbo);

    glClear(GL_DEPTH_BUFFER_BIT);

    meshes.at("particle")->material = materials["depth"];
    meshes.at("constraint")->material = materials["depth"];

    render_particles();
    render_constraints();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Render::render_second_pass()
{
    glViewport(0, 0, WIDTH, HEIGHT);

    Light::englighten();

    meshes.at("particle")->material = materials["lit_color"];
    meshes.at("constraint")->material = materials["lit_color"];

    render_particles();
    render_constraints();

//  meshes.at("container")->render(GL_TRIANGLES, false);
    meshes.at("floor")->render(GL_TRIANGLES, true);

//  meshes.at("grid")->render(GL_TRIANGLES, false);

//  Quad::render();
}

void Render::render_particles()
{
    for (const auto &particle : Physics::particles)
    {
        if (!particle.visible)
        {
            continue;
        }

        meshes.at("particle")->position = gla::lerp(particle.previous_position, particle.current_position, Tick::alpha());
        meshes.at("particle")->scale = static_cast<gla::vec3>(particle.radius) * 2.0F;

        meshes.at("particle")->render(GL_TRIANGLES, true);
    }
}

void Render::render_constraints()
{
    const float offset = 0.5F;

    for (const auto &constraint : Physics::constraints)
    {
        if (!constraint.visible)
        {
            continue;
        }

        const gla::vec3 p0_position = gla::lerp(constraint.p0->previous_position, constraint.p0->current_position, Tick::alpha());
        const gla::vec3 p1_position = gla::lerp(constraint.p1->previous_position, constraint.p1->current_position, Tick::alpha());

        const gla::vec3 delta = p1_position - p0_position;

        const float distance = delta.length();

        // basis vectors
        const gla::vec3 forward = delta.normalized();
        const gla::vec3 right = gla::vec3::cross(forward, gla::vec3::up()).normalized();
        const gla::vec3 up = gla::vec3::cross(right, forward).normalized();

        const gla::vec3 position = p0_position + forward * distance * offset;

        // extract Euler angles from the rotation matrix
        const gla::vec3 rotation =
        {
            gla::degrees(std::asin(forward.y)),                 // the y-component of the forward vector corresponds exactly to the sine of the angle on the unit circle
            gla::degrees(std::atan2(-forward.x, -forward.z)),   // project the *negated* forward vector onto the XZ plane and calculate its angle relative to the positive z-axis
            gla::degrees(std::atan2(right.y, up.y))             // calculate the angle of a vector formed by y-components of the right and the up vector relative to the horizon
        };

        const float scale_z = gla::vec3::distance(p0_position, p1_position) * offset;

        meshes.at("constraint")->position = position;
        meshes.at("constraint")->rotation = rotation;
        meshes.at("constraint")->scale = gla::vec3(1, 1, scale_z);

        meshes.at("constraint")->render(GL_TRIANGLES, true);
    }
}
