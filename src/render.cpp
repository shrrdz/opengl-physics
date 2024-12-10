#include "render.h"
#include "mesh.h"
#include "model.h"
#include "light.h"
#include "physics.h"
#include "shadow.h"
#include "quad.h"

void Render::initialize()
{
    shader.load("phong");
    shader_quad.load("quad");
    shader_depth.load("depth");

    Quad::initialize();
    Shadow::initialize();

    Mesh::meshes.emplace("particle", std::make_unique<Mesh>(Mesh(Model("sphere.obj").vertices)));

    Mesh::meshes.emplace("constraint", std::make_unique<Mesh>(Mesh(Model("cylinder.obj").vertices)));

    Mesh::meshes.emplace("container", std::make_unique<Mesh>(Mesh(Model("sphere.obj").vertices, Physics::container_position, gla::vec3(0, 0, 0), gla::vec3(Physics::container_radius) * 2.0F)));

    Mesh::meshes.emplace("floor", std::make_unique<Mesh>(Mesh(Model("plane.obj").vertices, gla::vec3(0, -8, 0), gla::vec3(0, 0, 0), gla::vec3(80, 80, 80))));
}

void Render::render()
{
    // first render pass
    glViewport(0, 0, Shadow::shadow_width, Shadow::shadow_height);

    glBindFramebuffer(GL_FRAMEBUFFER, Shadow::fbo);

    glClear(GL_DEPTH_BUFFER_BIT);

    render_particles(shader_depth);
    render_constraints(shader_depth);

//  Mesh::meshes.at("container")->render(GL_POINTS, false, false, true, COLOR_WHITE, shader_depth);
    Mesh::meshes.at("floor")->render(GL_TRIANGLES, true, true, false, COLOR_WHITE, shader_depth);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // second render pass
    glViewport(0, 0, WIDTH, HEIGHT);

    Light::englighten(shader);

    render_particles(shader);
    render_constraints(shader);

    Mesh::meshes.at("container")->render(GL_POINTS, false, false, true, COLOR_WHITE, shader);
    Mesh::meshes.at("floor")->render(GL_TRIANGLES, true, true, false, COLOR_WHITE, shader);

//  Quad::render(shader_quad);
}

void Render::render_particles(const Shader &shader)
{
    for (auto i{0uz}; i < Physics::active; i++)
    {
        Particle &particle = Physics::particles[i];

        Mesh::meshes.at("particle")->position = particle.current_position;
        Mesh::meshes.at("particle")->scale = static_cast<gla::vec3>(particle.radius) * 2.0F;

        Mesh::meshes.at("particle")->render(GL_TRIANGLES, true, false, false, COLOR_BASE, shader);
    }
}

void Render::render_constraints(const Shader &shader)
{
    const float offset = 0.5F;

    for (const Constraint &constraint : Physics::constraints)
    {
        const gla::vec3 delta = constraint.p1->current_position - constraint.p0->current_position;

        const float distance = delta.length();

        // basis vectors
        const gla::vec3 forward = delta.normalized();
        const gla::vec3 right = gla::vec3::cross(forward, gla::vec3::up()).normalized();
        const gla::vec3 up = gla::vec3::cross(right, forward).normalized();

        const gla::vec3 position = constraint.p1->current_position + forward * distance * offset;

        // extract Euler angles from the rotation matrix
        const gla::vec3 rotation =
        {
            gla::degrees(std::asin(forward.y)),                 // the y-component of the forward vector corresponds exactly to the sine of the angle on the unit circle
            gla::degrees(std::atan2(-forward.x, -forward.z)),   // project the *negated* forward vector onto the XZ plane and calculate its angle relative to the positive z-axis
            gla::degrees(std::atan2(right.y, up.y))             // calculate the angle of a vector formed by y-components of the right and the up vector relative to the horizon
        };

        const float scale_z = gla::vec3::distance(constraint.p0->current_position, constraint.p1->current_position) * offset;

        Mesh::meshes.at("constraint")->position = position;
        Mesh::meshes.at("constraint")->rotation = rotation;
        Mesh::meshes.at("constraint")->scale = gla::vec3(1, 1, scale_z);

        Mesh::meshes.at("constraint")->render(GL_TRIANGLES, true, false, false, COLOR_BASE, shader);
    }
}
