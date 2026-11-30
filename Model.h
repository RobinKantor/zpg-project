/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>

enum class VertexFormat
{
	PositionColor,
	PositionNormal,
	PositionColorNormal,
	PositionNormalColor,
	PositionNormalTexture
};

class Model {
private:
	GLuint VBO;
	GLuint VAO;
	GLsizei vertexCount;
	GLuint instanceVBO = 0;
	GLsizei instanceCount = 0;

public:
	Model(
		const float* points,
		int size,
		int vertexCount,
		VertexFormat format = VertexFormat::PositionNormal
	);
	~Model();

	void draw();
	void setInstances(const std::vector<glm::mat4>& matrices);
	void drawInstanced();
};
