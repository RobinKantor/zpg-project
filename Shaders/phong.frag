/**
 * @author Robin Kantor
 * @login KAN0310
 */

#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform vec3 lightPosition = vec3(0.0);
uniform vec3 lightColor = vec3(1.0);
uniform vec3 cameraPosition;

out vec4 FragColor;

uniform float constant = 1.0;
uniform float linear = 0.09;
uniform float quadratic = 0.032;

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

uniform Material material;

void main()
{
    vec3 toLight = lightPosition - worldPosition;
    float distanceToLight = length(toLight);

    float attenuation = clamp(
        1.0 / (constant + linear * distanceToLight + quadratic * distanceToLight * distanceToLight), 
        0.0, 1.0
    );

    vec3 normal = normalize(worldNormal);
    vec3 lightDirection = normalize(toLight);
    vec3 viewDirection = normalize(cameraPosition - worldPosition);

    float diffuseStrength = max(dot(normal, lightDirection), 0.0);
    float specularStrength = 0.0;
    if (diffuseStrength > 0.0)
    {
        vec3 reflectionDirection = reflect(-lightDirection, normal);
        float reflectionCosine = max(dot(viewDirection, reflectionDirection), 0.0);
        specularStrength = pow(reflectionCosine, material.shininess);
    }

    vec3 ambient = material.ambient * vertexColor;
    vec3 diffuse = material.diffuse * diffuseStrength * vertexColor * lightColor * attenuation;
    vec3 specular = material.specular * specularStrength * lightColor * attenuation;
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
