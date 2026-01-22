#version 330

// Input
in vec3 color;
// TODO(student): Get color value from vertex shader

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    // TODO(student): Write pixel out color
    out_color = vec4(color, 1);

}
