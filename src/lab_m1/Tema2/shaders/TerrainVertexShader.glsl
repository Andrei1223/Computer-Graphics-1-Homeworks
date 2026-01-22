#version 330

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec3 textureCoords;

uniform mat4 model;      // Model transformation matrix
uniform mat4 view;       // View (camera) matrix
uniform mat4 projection; // Projection matrix

uniform vec3 terrainColor1;
uniform vec3 terrainColor2;
uniform vec3 color;
uniform vec3 playerPosition;

uniform int isShadow;
uniform int isTerrain;

const float bias = 0.05;

out vec3 fragColor;
out float transparencyPercent;
out float distanta;

float random(in vec2 st)
{
    return fract(sin(dot(st.xy, vec2(12.9898,78.233))) * 58.5453123);
}

precision highp float;


float noise (in vec2 st)
{
    //return st.x * sin(st.y);
    //return st.x * 0.3 + st.y * 0.2;
    vec2 i = floor(st);
    vec2 f = fract(st);

    // Four corners in 2D of a tile
    float a = random(i);
    float b = random(i + vec2(1.0, 0.0));
    float c = random(i + vec2(0.0, 1.0));
    float d = random(i + vec2(1.0, 1.0));

    // Smooth Interpolation

    // Cubic Hermine Curve.  Same as SmoothStep()
    vec2 u = f*f*(3.0-2.0*f);
    // u = smoothstep(0.,1.,f);


    float aux1 = mix(a, b, u.x);
    float aux2 = (c - a) * u.y * (1.0f - u.x);
    float aux3 = (d - b) * u.x * u.y;

    return aux1 + aux2 + aux3;
}

// Function to calculate terrain height based on world coordinates
float calculateTerrainHeight(vec3 worldPos)
{
    return noise(worldPos.xz * 0.4) * 0.95;
}

void main()
{
    vec4 worldPosition = model * vec4(aPos, 1.0);
    vec3 worldPos = worldPosition.xyz; // Convert to world space
    vec4 finalPosition;

    // compute the distance from the player to create the fog efect
    vec3 aux = playerPosition - worldPos;
    distanta = sqrt(dot(aux, aux));

    if (isTerrain == 1) {
        // Generate terrain vertex
        float terrainHeight = calculateTerrainHeight(worldPos);
        vec3 terrainPosition = vec3(worldPos.x, terrainHeight, worldPos.z);

        transparencyPercent = 1.0;

        fragColor = mix(terrainColor1, terrainColor2, terrainHeight);

        finalPosition = projection * view * vec4(terrainPosition, 1.0);
    } else { // project other objects
        if (isShadow == 1) {
            fragColor = vec3(0,0,0);
            // use world-space position to calculate shadow projection
            vec2 shadowXZ = worldPos.xz;
            float terrainHeight = calculateTerrainHeight(worldPos);
            vec3 shadowPosition = vec3(worldPos.x, terrainHeight + bias, worldPos.z);

            transparencyPercent = 0.8; // Shadow transparency
            finalPosition = projection * view * vec4(shadowPosition, 1.0);
        } else {
            fragColor = aColor;

            // render normal object position
            transparencyPercent = 1.0;
            finalPosition = projection * view * model * vec4(aPos, 1.0);
        }
    }

    gl_Position = finalPosition;
}