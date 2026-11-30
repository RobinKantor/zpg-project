/**
 * @author Robin Kantor
 * @login KAN0310
 */

#include "Application.h"

#include <cstdio>

namespace
{
    const glm::vec3 secondCurvePoints[] = {
        {8.0f, 10.0f, 9.0f}, {18.0f, 12.0f, 6.0f}, {24.0f, 9.0f, -8.0f}
    };
}

void Application::addBezierFlight()
{
    for (int i = 0; i < 7; i++)
    {
        auto point = std::make_shared<DrawableObject>(sphereModel, ambientShader);
        auto translation = std::make_shared<Translation>(0.0f, 0.0f, 0.0f);
        auto transformation = std::make_shared<CompositeTransformation>();
        transformation->addTransformation(translation);
        transformation->addTransformation(std::make_shared<Scale>(0.2f, 0.2f, 0.2f));
        point->setTransformation(transformation);
        scene6->addObject(point);
        controlPoints.push_back(point);
        controlTranslations.push_back(translation);
    }
    bezierMovement = std::make_shared<BezierTransformation>(std::vector<glm::vec3>{
        {-24.0f, 9.0f, -8.0f}, {-17.0f, 12.0f, -14.0f}, {-8.0f, 10.0f, -9.0f},
        {0.0f, 10.0f, 0.0f}, secondCurvePoints[0], secondCurvePoints[1], secondCurvePoints[2]
    });
    updateBezierGeometry();

    auto airplane = std::make_shared<DrawableObject>(airplaneModel, phongShader);
    auto transformation = std::make_shared<CompositeTransformation>();
    transformation->addTransformation(bezierMovement);
    transformation->addTransformation(std::make_shared<Scale>(1.1f, 1.1f, 1.1f));
    airplane->setTransformation(transformation);
    scene6->addObject(airplane);
}

void Application::updateBezierGeometry()
{
    const auto& points = bezierMovement->getPoints();
    for (int i = 0; i < controlPoints.size(); i++)
    {
        controlPoints[i]->setVisible(i < points.size());
        if (i >= points.size())
            continue;
        const glm::vec3& p = points[i];
        controlTranslations[i]->setTranslation(p.x, p.y, p.z);
        glm::vec3 color = i % 3 == 0 ? glm::vec3(1.0f, 0.2f, 0.1f) : glm::vec3(0.15f, 0.5f, 1.0f);
        controlPoints[i]->setColor(i == selectedControlPoint ? glm::vec3(1.0f) : color);
    }
}

void Application::bezierKey(int key)
{
    if (key == GLFW_KEY_TAB)
        selectedControlPoint = (selectedControlPoint + 1) % static_cast<int>(bezierMovement->getPoints().size());
    else if (key == GLFW_KEY_B)
    {
        bezierSpline = !bezierSpline;
        auto points = bezierMovement->getPoints();
        if (bezierSpline)
        {
            for (const glm::vec3& point : secondCurvePoints)
                points.push_back(point);
        }
        else
            points.resize(4);
        bezierMovement->setPoints(points);
        selectedControlPoint = 0;
        std::printf("Letova draha: %s.\n", bezierSpline ? "spline" : "kubika");
    }
    else
    {
        glm::vec3 offset(
            (key == GLFW_KEY_RIGHT) - (key == GLFW_KEY_LEFT),
            (key == GLFW_KEY_PAGE_UP) - (key == GLFW_KEY_PAGE_DOWN),
            (key == GLFW_KEY_DOWN) - (key == GLFW_KEY_UP));
        if (glm::length(offset) == 0.0f)
            return;
        glm::vec3 p = bezierMovement->getPoints()[selectedControlPoint] + offset * 0.3f;
        bezierMovement->setPoint(selectedControlPoint, p);
    }
    updateBezierGeometry();
}
