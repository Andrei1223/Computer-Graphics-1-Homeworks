#version 330

// Input
in vec2 texcoord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;

uniform int mix_texture;
uniform int rotate;
uniform float time;

// TODO(student): Declare various other uniforms

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    vec2 aux;

    if (rotate == 1) {
        aux = vec2(time * 0.3, 0);
    } else {
        aux = vec2(0, 0);
    }

    vec4 color1 = texture(texture_1, texcoord + aux);
    vec4 color2 = texture(texture_2, texcoord + aux);

    if (mix_texture == 1) {
        out_color = mix(color1, color2, 0.5f);
    } else {
        out_color = color1;
    }

    if (out_color.a < 0.5) {
	    discard;
    }
    // TODO(student): Calculate the out_color using the texture2D() function.
}
