#version 330 core

layout (location = 0) in vec3 in_position;

uniform mat4x4 model;
uniform mat4x4 view_light;
uniform mat4x4 projection_light;

void main()
{
    gl_Position = projection_light * view_light * model * vec4(in_position, 1.0);
}
