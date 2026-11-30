/**
 * @author Robin Kantor
 * @login KAN0310
 */

#include "BezierTransformation.h"

#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <stdexcept>

BezierTransformation::BezierTransformation(const std::vector<glm::vec3>& points)
{
    setPoints(points);
}

int BezierTransformation::getSegmentCount() const
{
    return static_cast<int>((points.size() - 1) / 3);
}

const std::vector<glm::vec3>& BezierTransformation::getPoints() const
{
    return points;
}

void BezierTransformation::setPoints(const std::vector<glm::vec3>& points)
{
    if (points.size() < 4 || (points.size() - 1) % 3 != 0)
        throw std::invalid_argument("Bezier spline needs 3n + 1 control points.");

    this->points = points;
    parameter = 0.0f;
    direction = 1.0f;
}

void BezierTransformation::setPoint(int index, const glm::vec3& point)
{
    points.at(index) = point;
}

glm::vec3 BezierTransformation::getPosition(int segment, float t) const
{
    glm::mat4 A(
        glm::vec4(-1, 3, -3, 1),
        glm::vec4(3, -6, 3, 0),
        glm::vec4(-3, 3, 0, 0),
        glm::vec4(1, 0, 0, 0));
    int i = segment * 3;
    glm::mat4x3 B(points.at(i), points.at(i + 1), points.at(i + 2), points.at(i + 3));
    glm::vec4 parameters(t * t * t, t * t, t, 1.0f);
    return parameters * A * glm::transpose(B);
}

glm::vec3 BezierTransformation::getTangent(int segment, float t) const
{
    int i = segment * 3;
    float u = 1.0f - t;
    return 3.0f * u * u * (points.at(i + 1) - points.at(i))
        + 6.0f * u * t * (points.at(i + 2) - points.at(i + 1))
        + 3.0f * t * t * (points.at(i + 3) - points.at(i + 2));
}

glm::vec3 BezierTransformation::getPosition() const
{
    int segment = glm::min(static_cast<int>(parameter), getSegmentCount() - 1);
    return getPosition(segment, parameter - segment);
}

glm::vec3 BezierTransformation::getTangent() const
{
    int segment = glm::min(static_cast<int>(parameter), getSegmentCount() - 1);
    return direction * getTangent(segment, parameter - segment);
}

void BezierTransformation::update(float deltaTime)
{
    parameter += direction * deltaTime * 0.2f;
    float end = static_cast<float>(getSegmentCount());
    while (parameter > end || parameter < 0.0f)
    {
        if (parameter > end)
        {
            parameter = 2.0f * end - parameter;
            direction = -1.0f;
        }
        else
        {
            parameter = -parameter;
            direction = 1.0f;
        }
    }
}

glm::mat4 BezierTransformation::getMatrix() const
{
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), getPosition());
    glm::vec3 tangent = getTangent();
    if (glm::length(tangent) < 0.0001f)
        return matrix;

    float yaw = std::atan2(-tangent.z, tangent.x);
    float pitch = std::atan2(tangent.y, glm::length(glm::vec2(tangent.x, tangent.z)));
    matrix = glm::rotate(matrix, yaw, glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::rotate(matrix, pitch, glm::vec3(0.0f, 0.0f, 1.0f));
}
