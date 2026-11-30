/**
 * @author Robin Kantor
 * @login KAN0310
 */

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

struct Light
{
    int type;
    vec3 position;
    vec3 direction;
    vec3 color;
    float constant;
    float linear;
    float quadratic;
    float innerCutoff;
    float outerCutoff;
};

const int DIRECTIONAL_LIGHT = 1;
const int SPOT_LIGHT = 2;

uniform Light lights[MAX_LIGHTS];

uniform Material material;
uniform int numberOfLights;
uniform vec3 cameraPosition;
uniform int spotFalloff = 2;

float distanceAttenuation(Light light, float distanceToLight)
{
    float denominator = light.constant + light.linear * distanceToLight
        + light.quadratic * distanceToLight * distanceToLight;
    return clamp(1.0 / denominator, 0.0, 1.0);
}

float spotIntensity(Light light, vec3 lightDirection)
{
    float angleCosine = dot(normalize(light.direction), -lightDirection);
    if (spotFalloff == 0)
        return step(light.outerCutoff, angleCosine);

    float edge = clamp((angleCosine - light.outerCutoff)
        / (light.innerCutoff - light.outerCutoff), 0.0, 1.0);
    if (spotFalloff == 1)
        return edge;

    return smoothstep(0.0, 1.0, edge);
}

void main()
{
    vec3 normal = normalize(worldNormal);
    vec3 viewDirection = normalize(cameraPosition - worldPosition);
    vec3 result = material.ambient * vertexColor;

    for (int i = 0; i < numberOfLights; i++)
    {
        Light light = lights[i];
        vec3 lightDirection;
        float attenuation = 1.0;

        if (light.type == DIRECTIONAL_LIGHT)
        {
            lightDirection = normalize(-light.direction);
        }
        else
        {
            vec3 toLight = light.position - worldPosition;
            lightDirection = normalize(toLight);
            attenuation = distanceAttenuation(light, length(toLight));
        }
        if (light.type == SPOT_LIGHT)
            attenuation *= spotIntensity(light, lightDirection);

        float diffuseStrength = max(dot(normal, lightDirection), 0.0);
        float specularStrength = 0.0;
        if (diffuseStrength > 0.0)
        {
            vec3 reflectionDirection = reflect(-lightDirection, normal);
            float reflectionCosine = max(dot(viewDirection, reflectionDirection), 0.0);
            specularStrength = pow(reflectionCosine, material.shininess);
        }

        vec3 diffuse = material.diffuse * diffuseStrength * vertexColor * light.color * attenuation;
        vec3 specular = material.specular * specularStrength * light.color * attenuation;
        result += diffuse + specular;
    }

    FragColor = vec4(result, 1.0);
}
