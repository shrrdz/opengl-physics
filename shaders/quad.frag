#version 330 core

in vec2 frag_texcoord;

uniform sampler2D depth_texture;

out vec4 frag_color;

void main()
{
    float depth_value = texture(depth_texture, frag_texcoord).r;

    frag_color = vec4(vec3(depth_value), 1.0);
}
