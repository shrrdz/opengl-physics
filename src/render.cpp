#include "render.h"
#include "mesh.h"
#include "model.h"
#include "light.h"
#include "physics.h"

void Render::initialize()
{
    shader.load("phong");

    Light::shader = shader;

    Mesh object = Mesh(Model("sphere.obj").vertices, shader);

    Mesh constraint = Mesh(Model("cylinder.obj").vertices, shader, gla::vec3(0, 0, 0), gla::vec3(0, 0, 0), gla::vec3(1, 1, 1));

    shader.load("standard");

    Mesh container = Mesh(Model("sphere.obj").vertices, shader, Physics::container_position, gla::vec3(0, 0, 0), gla::vec3(Physics::container_radius) * 2.0F);
}

void Render::render()
{
    Light::englighten();

    render_objects();
    render_constraints();

    Mesh::meshes[2].render(GL_POINTS, false);
}

void Render::render_objects()
{
    for (int i = 0; i < Physics::active; i++)
    {
        Object &object = Physics::objects[i];

        Mesh::meshes[0].position = object.current_position;
        Mesh::meshes[0].scale = static_cast<gla::vec3>(object.radius) * 2.0F;

        Mesh::meshes[0].render(GL_TRIANGLES, true);
    }
}

void Render::render_constraints()
{
    const float offset = 0.5F;

    for (const Constraint &constraint : Physics::constraints)
    {
        const gla::vec3 delta = constraint.o1->current_position - constraint.o0->current_position;

        const float distance = delta.length();

        // basis vectors
        const gla::vec3 forward = delta.normalized();
        const gla::vec3 right = gla::vec3::cross(forward, gla::vec3::up()).normalized();
        const gla::vec3 up = gla::vec3::cross(right, forward).normalized();

        const gla::vec3 position = constraint.o1->current_position + forward * distance * offset;

        // extract Euler angles from the rotation matrix
        const gla::vec3 rotation =
        {
            gla::degrees(std::asin(forward.y)),                 // the y-component of the forward vector corresponds exactly to the sine of the angle on the unit circle
            gla::degrees(std::atan2(-forward.x, -forward.z)),   // project the *negated* forward vector onto the XZ plane and calculate its angle relative to the positive z-axis
            gla::degrees(std::atan2(right.y, up.y))             // calculate the angle of a vector formed by y-components of the right and the up vector relative to the horizon
        };

        const float scale_z = gla::vec3::distance(constraint.o0->current_position, constraint.o1->current_position) * offset;

        Mesh::meshes[1].position = position;
        Mesh::meshes[1].rotation = rotation;
        Mesh::meshes[1].scale = gla::vec3(1, 1, scale_z);

        Mesh::meshes[1].render(GL_TRIANGLES, true);
    }
}
