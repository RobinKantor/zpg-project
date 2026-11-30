/**
 * @author Robin Kantor
 * @login KAN0310
 */

#version 330 core

layout (location = 0) in vec3 position;
layout (location = 2) in vec3 normal;
layout (location = 3) in mat4 instanceMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform int colorMode = 0;
uniform vec3 objectColor = vec3(1.0);

void main()
{
    vec4 world = instanceMatrix * vec4(position, 1.0);
    worldPosition = world.xyz;
    worldNormal = normalize(mat3(instanceMatrix) * normal);
    vertexColor = objectColor;
    if (colorMode == 2)
    {
        if (gl_VertexID < 36444)
            vertexColor = vec3(0.35, 0.16, 0.06);
        else
            vertexColor = vec3(0.12, 0.55, 0.08);
    }
    gl_Position = projectionMatrix * viewMatrix * world;
}
