#version 330

// input
in vec2 texcoord;
in float height;

in vec3 world_position;
in vec3 world_normal;

// uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;

uniform int isTerrain;
uniform int isSun;

uniform vec3 light_direction;
uniform vec3 light_position[5];
uniform vec3 light_color[5];
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

// Output
layout(location = 0) out vec4 out_color;

const float highLimit = 3.0;
const float lowLimit = 0.5;

float f(float h)
{
    return (h - lowLimit) / (highLimit - lowLimit);
}

uniform int spotlight; // 0 = nu este spotlight, 1 = este spotlight
uniform float angle[5]; // Unghiurile de spot ale luminilor

vec3 phong(float factor_atenuare, int i)
{
    float ambient_light = 0.25;
    float diffuse_light = 0.3;
    float specular_light = 0.0;

    vec3 L = normalize( light_position[i] - world_position );
    vec3 V = normalize( eye_position - world_position );

    diffuse_light = material_kd * ambient_light * max (dot(world_normal,L), 0.0);

    vec3 R = reflect(-L, world_normal);


    if (diffuse_light > 0.0)
    {
        specular_light = material_ks * ambient_light * pow(max(dot(V, R), 0.0), material_shininess);
    }

    return ambient_light + factor_atenuare * (diffuse_light + specular_light) * light_color[i];
}

void main()
{
    vec3 color1 = texture(texture_1, texcoord).rgb;
    vec3 color2 = texture(texture_2, texcoord).rgb;
    vec3 aux;

    if (isTerrain == 1) {
        if (height >= highLimit) {
            aux = color1;
        } else if (height <= lowLimit) {
            aux = color2;
        } else {
            aux = mix(color2, color1, f(height));
        }
    } else {
        aux = color1;
    }

    vec3 light = vec3(0.0);

    for (int i = 0; i < 5; i++) {
        // Calculăm distanța dintre lumină și punctul pe teren
        float dist_to_light = distance(world_position, light_position[i]) / 4.0;

        // Atenuarea quadratică
        float factor_atenuare = 1.0 / (dist_to_light * dist_to_light + 0.1); // Adăugăm un offset pentru a evita intensitatea extremă

        // Calculăm iluminarea folosind modelul Phong
        light += phong(factor_atenuare, i);
    }

    if (isSun == 1)
        light = vec3(0.8);

    // Aplicăm iluminarea calculată asupra culorii terenului
    out_color = vec4(aux * light * 0.3, 1.0);
}
