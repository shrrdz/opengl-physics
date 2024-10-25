#version 330 core

layout (location = 0) in vec3 in_position;
layout (location = 1) in vec3 in_normal;

uniform mat4x4 model;
uniform mat4x4 view;
uniform mat4x4 projection;

out vec3 frag_position;
out vec3 frag_normal;

void main()
{
    frag_position = vec3(model * vec4(in_position, 1.0));
    frag_normal   = mat3(transpose(inverse(model))) * in_normal;

    gl_Position = projection * view * vec4(frag_position, 1.0);
}
