#version 330 core

#define MAX_LIGHTS 16

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

out vec4 FragColor;

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct GPULight
{
    vec4 position;
    vec4 diffuse;
    vec4 specular;
    vec4 directionType;
    vec4 attenuation;
    vec4 cutoff;
};

layout(std140) uniform LightBuffer
{
    GPULight lightData[MAX_LIGHTS];
};

uniform Material material;
uniform int numberOfLights;
uniform vec3 cameraPosition;
uniform int spotFalloff = 2;

void main()
{
    vec3 normal = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);

    vec3 result = material.ambient * vertexColor;

    for (int i = 0; i < numberOfLights; i++)
    {
        GPULight light = lightData[i];

        vec3 lightDir;
        float att = 1.0;

        if (int(light.directionType.w) == 1) // Directional
        {
            lightDir = normalize(-light.directionType.xyz);
        }
        else // Point
        {
            vec3 offset = light.position.xyz - worldPosition;
            float distance = length(offset);

            lightDir = normalize(offset);
            att = clamp(
                1.0 / (
                    light.attenuation.x
                    + light.attenuation.y * distance
                    + light.attenuation.z * distance * distance
                ),
                0.0, 1.0
            );
        }
        if (int(light.directionType.w) == 2) // Spot
        {
            float spot = dot(
                normalize(light.directionType.xyz),
                -lightDir
            );

            float intensity;

            if (spotFalloff == 0)
            {
                intensity = step(light.cutoff.y, spot);
            }
            else
            {
                float t = clamp(
                    (spot - light.cutoff.y) /
                    (light.cutoff.x - light.cutoff.y),
                    0.0, 1.0
                );

                if (spotFalloff == 1)
                    intensity = t;
                else
                    intensity = smoothstep(0.0, 1.0, t);
            }

            att *= intensity;
        }

        float diff = max(dot(normal, lightDir), 0.0);

        float spec = 0.0;
        if (diff > 0.0)
        {
            vec3 reflectDir = reflect(-lightDir, normal);
            spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
        }

        vec3 diffuse = material.diffuse * diff * vertexColor * light.diffuse.rgb * att;
        vec3 specular = material.specular * spec * light.specular.rgb * att;

        result += diffuse + specular;
    }

    FragColor = vec4(result, 1.0);
}
