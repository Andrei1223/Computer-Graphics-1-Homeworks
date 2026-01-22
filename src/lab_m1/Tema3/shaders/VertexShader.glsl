#version 330

// Input
layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texture_coord;
layout(location = 3) in vec3 v_color;

// uniform properties
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

// heightmap texture
uniform sampler2D h_map;

// flags that are used to mark which object is rendering
uniform int deformate;
uniform int isTerrain;

// output
out vec2 texcoord;
out float height;

// used for shadow in fragment shader
out vec3 world_position;
out vec3 world_normal;

const float Y_OFFSET = 10;

float textelSize = 1.0 / 256.0;

void main()
{
    vec3 new_position = v_position;
    vec3 new_normal = v_normal;


    if (deformate == 1) {
        if (-0.5 <= v_position.y && v_position.y <= 0) {
            new_position.y = v_position.y * 2.0;
        }
    }
    height = 0;


    if (isTerrain == 1) {
        new_position.y = Y_OFFSET * texture(h_map, v_texture_coord).r;

        height = new_position.y;

        float h = new_position.y;
        float h_right = Y_OFFSET * texture(h_map, v_texture_coord + vec2(textelSize, 0)).r;
        float h_up = Y_OFFSET * texture(h_map, v_texture_coord + vec2(0, textelSize)).r;

        float deltaX = h_right - h;
        float deltaZ = h_up - h;

        vec3 tangentaOS = vec3(textelSize, deltaX, 0);
        vec3 bitangentaOS = vec3(0, deltaZ, textelSize);


        vec3 tangentaWS = (Model * vec4(tangentaOS, 0)).xyz;
        vec3 bitangentaWS = (Model * vec4(bitangentaOS, 0)).xyz;

        // compute the new normal
        new_normal = normalize(cross(bitangentaWS, tangentaWS));
    }


    world_position = (Model * vec4(new_position, 1)).xyz;
    world_normal = normalize( mat3(Model) * new_normal);

    gl_Position = Projection * View * Model * vec4(new_position, 1.0);

    texcoord = v_texture_coord;
}
