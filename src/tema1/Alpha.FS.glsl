#version 330

// Input
in vec3 frag_color;
in float frag_alpha;

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    out_color = vec4(frag_color, frag_alpha);
}
