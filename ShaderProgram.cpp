/**
 * @author Robin Kantor
 * @login KAN0310
 */

#include "ShaderProgram.h"
#include "Camera.h"

#include <glm/gtc/type_ptr.hpp>

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

GLuint ShaderProgram::createShaderFromFile(GLenum shaderType, const char* shaderFile)
{
    std::ifstream file(shaderFile);
    if (!file.is_open())
    {
        std::cerr << "Unable to open shader: " << shaderFile << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    const char* source = shaderCode.c_str();
    GLuint shader = glCreateShader(shaderType);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        std::cerr << shaderFile << ": " << infoLog << std::endl;
        glDeleteShader(shader);
        std::exit(EXIT_FAILURE);
    }

    return shader;
}

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile, Camera* camera)
    : camera(camera)
{
    GLuint vertexShader = createShaderFromFile(GL_VERTEX_SHADER, vertexFile);
    GLuint fragmentShader = createShaderFromFile(GL_FRAGMENT_SHADER, fragmentFile);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "Shader link failed: " << infoLog << std::endl;
        std::exit(EXIT_FAILURE);
    }

    GLuint block = glGetUniformBlockIndex(shaderProgram, "LightBuffer");

    if (block != GL_INVALID_INDEX)
    {
        glUniformBlockBinding(shaderProgram, block, 0);

        glGenBuffers(1, &lightBuffer);
        glBindBuffer(GL_UNIFORM_BUFFER, lightBuffer);
        glBufferData(GL_UNIFORM_BUFFER,
            sizeof(GPULight) * MAX_LIGHTS, nullptr, GL_DYNAMIC_DRAW);
        glBindBuffer(GL_UNIFORM_BUFFER, 0);
    }

    camera->attach(this);
}

ShaderProgram::~ShaderProgram()
{
    camera->detach(this);

    if (lightBuffer != 0)
        glDeleteBuffers(1, &lightBuffer);

    glDeleteProgram(shaderProgram);
}

void ShaderProgram::updateCamera(const Camera& camera)
{
    setUniform("viewMatrix", camera.getViewMatrix());
    setUniform("projectionMatrix", camera.getProjectionMatrix());
    const glm::vec3& position = camera.getPosition();
    setUniform("cameraPosition", position.x, position.y, position.z);
}

void ShaderProgram::use()
{
    glUseProgram(shaderProgram);
}

void ShaderProgram::setUniform(const char* name, float value)
{
    use();
    glUniform1f(glGetUniformLocation(shaderProgram, name), value);
}

void ShaderProgram::setUniform(const char* name, int value)
{
    use();
    glUniform1i(glGetUniformLocation(shaderProgram, name), value);
}

void ShaderProgram::setUniform(const char* name, float x, float y, float z)
{
    use();
    glUniform3f(glGetUniformLocation(shaderProgram, name), x, y, z);
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& vector)
{
    use();
    glUniform3fv(glGetUniformLocation(shaderProgram, name), 1, glm::value_ptr(vector));
}

void ShaderProgram::setUniform(const char* name, const glm::vec4& vector)
{
    use();
    glUniform4fv(glGetUniformLocation(shaderProgram, name), 1, glm::value_ptr(vector));
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& matrix)
{
    use();
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void ShaderProgram::setLight(const Light& light)
{
    setUniform("lightPosition",
        light.position.x, light.position.y, light.position.z);

    setUniform("lightColor",
        light.color.x, light.color.y, light.color.z);

    setUniform("constant", light.constant);
    setUniform("linear", light.linear);
    setUniform("quadratic", light.quadratic);
}

void ShaderProgram::setLights(const std::vector<Light>& lights)
{
    if (lightBuffer == 0)
        return;

    int count = static_cast<int>(lights.size());
    if (count > MAX_LIGHTS)
        count = MAX_LIGHTS;

    GPULight data[MAX_LIGHTS]{};

    for (int i = 0; i < count; i++)
    {
        const Light& light = lights[i];

        data[i].position = glm::vec4(light.position, 1.0f);
        data[i].diffuse = glm::vec4(light.color, 1.0f);
        data[i].specular = glm::vec4(light.color, 1.0f);

        data[i].directionType = glm::vec4(
            light.direction,
            static_cast<float>(light.type)
        );

        data[i].attenuation = glm::vec4(
            light.constant, light.linear, light.quadratic, 0.0f
        );

        data[i].cutoff = glm::vec4(
            light.innerCutoff, light.outerCutoff, 0.0f, 0.0f
        );
    }

    glBindBuffer(GL_UNIFORM_BUFFER, lightBuffer);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(data), data);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, lightBuffer);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    setUniform("numberOfLights", count);
}