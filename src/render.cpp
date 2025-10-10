#include "render.h"
#include "marching.h"
#include "physics.h"
#include "screen.h"
#include "shadow.h"
#include "light.h"
#include "quad.h"

void Render::initialize()
{
    shaders.emplace("phong", std::make_shared<Shader>("phong.vert", "phong.frag"));
    shaders.emplace("quad", std::make_shared<Shader>("quad.vert", "quad.frag"));
    shaders.emplace("depth", std::make_shared<Shader>("depth.vert", "depth.frag"));
    shaders.emplace("phong_instanced", std::make_shared<Shader>("instanced/phong.vert", "phong.frag"));
    shaders.emplace("depth_instanced", std::make_shared<Shader>("instanced/depth.vert", "depth.frag"));

    Quad::initialize();
    Shadow::initialize();

    Marching::initialize(gla::vec3(0, 0, 0), gla::vec3(10, 16, 10));

    Quad::shader = shaders.at("quad");
    Bounds::shader = shaders.at("phong");

    materials.emplace("missing", std::make_shared<Material>(COLOR_ERROR, false, false, true, shaders.at("phong"), shaders.at("phong_instanced")));
    materials.emplace("lit_color", std::make_shared<Material>(COLOR_BASE, true, false, false, shaders.at("phong"), shaders.at("phong_instanced")));
    materials.emplace("unlit_color", std::make_shared<Material>(COLOR_WHITE, true, false, true, shaders.at("phong"), shaders.at("phong_instanced")));
    materials.emplace("lit_texture", std::make_shared<Material>(COLOR_WHITE, true, true, false, shaders.at("phong"), shaders.at("phong_instanced")));

    meshes.emplace("particle", std::make_unique<Mesh>(Model("sphere.obj"), materials.at("lit_color"), Transform(), true));
    meshes.emplace("constraint", std::make_unique<Mesh>(Model("cylinder.obj"), materials.at("lit_color")));
    meshes.emplace("container", std::make_unique<Mesh>(Model("cube.obj"), materials.at("unlit_color")));
    meshes.emplace("floor", std::make_unique<Mesh>(Model("plane.obj"), materials.at("lit_texture"), Transform(gla::vec3(0, -8, 0), gla::vec3(0, 0, 0), gla::vec3(100, 100, 100))));
    meshes.emplace("grid", std::make_unique<Mesh>(Grid(40, 40, 0.35F), materials.at("unlit_color"), Transform(gla::vec3(0, -3.5F, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1))));
    meshes.emplace("marched", std::make_unique<Mesh>(materials.at("lit_color")));
}

void Render::render()
{
    Marching::run(*meshes.at("marched"));

    render_first_pass();
    render_second_pass();
}

void Render::render_all(bool depth_pass)
{
    render_cloths(depth_pass);
//  render_container(depth_pass);
//  render_particles(depth_pass);
    render_constraints(depth_pass);

    meshes.at("floor")->render(GL_TRIANGLES, true, true, depth_pass);
    meshes.at("marched")->render(GL_TRIANGLES, true, true, depth_pass);
}

void Render::render_first_pass()
{
    glViewport(0, 0, Shadow::shadow_width, Shadow::shadow_height);

    glBindFramebuffer(GL_FRAMEBUFFER, Shadow::fbo);

    glClear(GL_DEPTH_BUFFER_BIT);

    render_all(true);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Render::render_second_pass()
{
    glViewport(0, 0, Screen::width(), Screen::height());

    Light::englighten(*shaders.at("phong"));
    Light::englighten(*shaders.at("phong_instanced"));

    render_all(false);

//  Quad::render();
}

void Render::render_cloths(bool depth_pass)
{
    for (const auto &cloth : Physics::cloths)
    {
        cloth->render(GL_TRIANGLES, false, depth_pass);
    }
}

void Render::render_container(bool depth_pass)
{
    meshes.at("container")->transform.position = Physics::container->position;
    meshes.at("container")->transform.scale = Physics::container->scale;

    meshes.at("container")->render(GL_TRIANGLES, false, true, depth_pass);
}

void Render::render_particles(bool depth_pass)
{
    meshes.at("particle")->instances.clear();

    for (const auto &particle : Physics::particles)
    {
        if (!particle->visible)
        {
            continue;
        }

        const gla::vec3 position = gla::lerp(particle->previous_position, particle->current_position, Tick::alpha());
        const gla::vec3 scale = static_cast<gla::vec3>(particle->radius) * 2.0F;

        meshes.at("particle")->instances.emplace_back(Instance(position, scale));
    }

    if (!meshes.at("particle")->instances.empty())
    {
        meshes.at("particle")->render(GL_TRIANGLES, true, true, depth_pass);
    }
}

void Render::render_constraints(bool depth_pass)
{
    const float offset = 0.5F;

    for (const auto &constraint : Physics::constraints)
    {
        if (!constraint->visible)
        {
            continue;
        }

        const gla::vec3 p0_position = gla::lerp(constraint->p0->previous_position, constraint->p0->current_position, Tick::alpha());
        const gla::vec3 p1_position = gla::lerp(constraint->p1->previous_position, constraint->p1->current_position, Tick::alpha());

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

        meshes.at("constraint")->transform = Transform(position, rotation, gla::vec3(1, 1, scale_z));

        meshes.at("constraint")->render(GL_TRIANGLES, true, true, depth_pass);
    }
}
