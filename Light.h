/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#include <glm/glm.hpp>

enum class LightType {
    Point = 0,
    Directional = 1,
    Spot = 2
};

class Light
{
public:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 color = glm::vec3(1.0f);
    LightType type = LightType::Point;
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    float innerCutoff = glm::cos(glm::radians(12.5f));
    float outerCutoff = glm::cos(glm::radians(25.0f));

    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};