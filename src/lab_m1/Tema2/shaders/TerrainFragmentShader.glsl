#version 330

in vec3 fragColor;
in float transparencyPercent;
in float distanta;

out vec4 FragColor;

void main()
{
    float fogMaxDistance = 50.0;

    // normalize distance for fog effect
    float fogFactor = clamp(distanta / fogMaxDistance, 0.0, 1.0);

    // mix fog color with fragment color based on fogFactor
    vec3 fogColor = vec3(187/256.0, 189/256.0, 191/256.0);

    vec3 finalColor = mix(fogColor, fragColor, 1.0 - fogFactor);
    FragColor = vec4(finalColor, transparencyPercent);
}
