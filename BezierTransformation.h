/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#include "Transformation.h"
#include <vector>

class BezierTransformation : public Transformation
{
private:
    std::vector<glm::vec3> points;
    float parameter = 0.0f;
    float direction = 1.0f;

public:
    explicit BezierTransformation(const std::vector<glm::vec3>& points);
    int getSegmentCount() const;
    const std::vector<glm::vec3>& getPoints() const;
    void setPoints(const std::vector<glm::vec3>& points);
    void setPoint(int index, const glm::vec3& point);
    glm::vec3 getPosition(int segment, float t) const;
    glm::vec3 getTangent(int segment, float t) const;
    glm::vec3 getPosition() const;
    glm::vec3 getTangent() const;
    void update(float deltaTime);
    glm::mat4 getMatrix() const override;
};
