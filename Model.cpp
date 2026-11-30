/**
 * @author Robin Kantor
 * @login KAN0310
 */

#include "Model.h"

Model::Model(const float* points, int size, int vertexCount, VertexFormat format)
    : vertexCount(vertexCount)
{

    bool hasColor = format != VertexFormat::PositionNormal;
    bool hasNormal = format != VertexFormat::PositionColor;
    int colorOffset = format == VertexFormat::PositionNormalColor ? 6 : 3;
    int normalOffset = format == VertexFormat::PositionColorNormal ? 6 : 3;

    int valuesPerVertex = 6;
    if (format == VertexFormat::PositionColorNormal || format == VertexFormat::PositionNormalColor) {
        valuesPerVertex = 9;
    }
    else if (format == VertexFormat::PositionNormalTexture) {
        valuesPerVertex = 8;
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, points, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, valuesPerVertex * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    if (format == VertexFormat::PositionNormalTexture)
    {
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, valuesPerVertex * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, valuesPerVertex * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
    }
    else
    {
        if (hasColor)
        {
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, valuesPerVertex * sizeof(float),
                reinterpret_cast<void*>(colorOffset * sizeof(float)));
            glEnableVertexAttribArray(1);
        }
        else
            glVertexAttrib3f(1, 1.0f, 1.0f, 1.0f);

        if (hasNormal)
        {
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, valuesPerVertex * sizeof(float),
                reinterpret_cast<void*>(normalOffset * sizeof(float)));
            glEnableVertexAttribArray(2);
        }
        else
            glVertexAttrib3f(2, 0.0f, 1.0f, 0.0f);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Model::~Model()
{
    glDeleteBuffers(1, &instanceVBO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Model::draw()
{
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}

void Model::setInstances(const std::vector<glm::mat4>& matrices)
{
    instanceCount = static_cast<GLsizei>(matrices.size());
    if (instanceVBO == 0)
        glGenBuffers(1, &instanceVBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);
    for (GLuint i = 0; i < 4; i++)
    {
        glEnableVertexAttribArray(3 + i);
        glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4),
            reinterpret_cast<void*>(i * sizeof(glm::vec4)));
        glVertexAttribDivisor(3 + i, 1);
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Model::drawInstanced()
{
    glBindVertexArray(VAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
    glBindVertexArray(0);
}
