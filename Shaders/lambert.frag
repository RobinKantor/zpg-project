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

uniform float constant = 1.0;
uniform float linear = 0.09;
uniform float quadratic = 0.032;

out vec4 FragColor;

void main()
{
    float distance = length(lightPosition - worldPosition);

    float att = 1.0 / (constant + linear * distance + quadratic * (distance * distance));

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    float diff = max(dot(normal, lightDir), 0.0);

    vec3 diffuse = diff * vertexColor * lightColor * att;

    FragColor = vec4(diffuse, 1.0);
}
