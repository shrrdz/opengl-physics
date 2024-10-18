#version 330 core

layout (location = 0) in vec3 in_position;

uniform mat4x4 view;
uniform mat4x4 projection;

void main()
{
    gl_Position = projection * view * vec4(in_position, 1.0);
}
