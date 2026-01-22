#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction[2];
uniform vec3 light_position[2];
uniform vec3 eye_position;

uniform float angle[2];

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

uniform int spotlight;

// TODO(student): Declare any other uniforms

uniform vec3 object_color;

// Output
layout(location = 0) out vec4 out_color;

float phong(float factor_atenuare, int i)
{
    float ambient_light = 0.25;
    float diffuse_light = 0;
    float specular_light = 0;

    vec3 L = normalize( light_position[i] - world_position );
    vec3 V = normalize( eye_position - world_position );

    diffuse_light = material_kd * ambient_light * max (dot(world_normal,L), 0.0);

    // TODO(student): Compute specular light component
    vec3 R = reflect(-L, world_normal);

    // It's important to distinguish between "reflection model" and
    // "shading method". In this shader, we are experimenting with the Phong
    // (1975) and Blinn-Phong (1977) reflection models, and we are using the
    // Phong (1975) shading method. Don't mix them up!
    if (diffuse_light > 0)
    {
        specular_light = material_ks * ambient_light * pow(max(dot(V, R), 0), material_shininess);
    }

    return ambient_light + factor_atenuare * (diffuse_light + specular_light);
}


void main()
{
    // TODO(student): Define ambient, diffuse and specular light components


    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.

    float light = 0;

    // TODO(student): Compute the total light. You can just add the components
    // together, but if you're feeling extra fancy, you can add individual
    // colors to the light components. To do that, pick some vec3 colors that
    // you like, and multiply them with the respective light components.
    for (int i = 0; i <= 1; i++) {
        float factor_atenuare_normal = phong(1 / pow(distance(world_position, light_position[i]), 2), i);
        if (spotlight == 1) {
            vec3 L = normalize( light_position[i] - world_position );
            float cut_off = angle[i];
            float spot_light = dot(-L, light_direction[i]);
            float spot_light_limit = cos(cut_off);

            float linear_att = (spot_light - spot_light_limit) / (1.0f - spot_light_limit);
            float light_att_factor = pow(linear_att, 2);

            if (spot_light > spot_light_limit)
            {
                // Quadratic attenuation
                // fragmentul este iluminat de spot, deci se calculeaza valoarea luminii conform  modelului Phong
                // se calculeaza atenuarea luminii
                light += phong(light_att_factor, i);
            } else {
                light += 0.1;
            }
        } else {
            light += phong(factor_atenuare_normal,i);
        }
    }

    out_color = vec4(object_color * light, 1);


    // TODO(student): Write pixel out color
    

}
