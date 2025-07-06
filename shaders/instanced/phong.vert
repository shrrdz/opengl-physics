#version 330 core

layout (location = 0) in vec3 in_position;
layout (location = 1) in vec3 in_normal;
layout (location = 2) in vec2 in_texcoord;
layout (location = 3) in vec3 in_instance_position;
layout (location = 4) in vec3 in_instance_scale;

uniform mat4x4 view;
uniform mat4x4 projection;

uniform mat4x4 view_light;
uniform mat4x4 projection_light;

out vec3 frag_position;
out vec3 frag_normal;
out vec2 frag_texcoord;

out vec4 frag_light_position;
out vec4 frag_relative_position;

void main()
{
    frag_position = (in_position * in_instance_scale) + in_instance_position;
    frag_normal = in_normal / in_instance_scale;
    frag_texcoord = in_texcoord;

    frag_light_position = projection_light * view_light * vec4(frag_position, 1.0);
    frag_relative_position = view * vec4(frag_position, 1.0);

    gl_Position = projection * frag_relative_position;
}
