#version 330 core

layout (location = 0) in vec3 in_position;
layout (location = 3) in vec3 in_instance_position;
layout (location = 4) in vec3 in_instance_scale;

uniform mat4x4 view_light;
uniform mat4x4 projection_light;

void main()
{
    vec3 world_position = (in_position * in_instance_scale) + in_instance_position;

    gl_Position = projection_light * view_light * vec4(world_position, 1.0);
}
