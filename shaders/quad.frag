#version 330 core

in vec2 frag_texcoord;

out vec4 frag_color;

void main()
{
    frag_color = vec4(frag_texcoord, 0.0, 1.0);
}
