/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#include "CameraObserver.h"
#include "Light.h"

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>


struct alignas(16) GPULight
{
	glm::vec4 position;
	glm::vec4 diffuse;
	glm::vec4 specular;

	glm::vec4 directionType; // xyz = smìr, w = typ
	glm::vec4 attenuation;   // x = constant, y = linear, z = quadratic
	glm::vec4 cutoff;        // x = innerCutoff, y = outerCutoff
};

class Camera;
class ShaderProgram : public CameraObserver {
private:
	GLuint shaderProgram;
	Camera* camera;
	static const int MAX_LIGHTS = 16;
	GLuint lightBuffer = 0;

	GLuint createShaderFromFile(
		GLenum shaderType,
		const char* shaderFile
	);

public:
	ShaderProgram(const char* vertexFile, const char* fragmentFile, Camera* camera);
	~ShaderProgram() override;
	void updateCamera(const Camera& camera) override;
	void use();
	void setUniform(const char* name, float value);
	void setUniform(const char* name, int value);
	void setUniform(const char* name, float x, float y, float z);
	void setUniform(const char* name, const glm::vec3& vector);
	void setUniform(const char* name, const glm::vec4& vector);
	void setUniform(const char* name, const glm::mat4& matrix);
	void setLight(const Light& light);
	void setLights(const std::vector<Light>& lights);
};
