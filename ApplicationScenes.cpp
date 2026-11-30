/**
 * @author Robin Kantor
 * @login KAN0310
 */

#include "Application.h"

#include <glm/gtc/matrix_transform.hpp>
#include <cstdio>

#include <glm/gtc/constants.hpp>
#include <random>
#include <string>

void Application::createScenes()
{
    scene1 = new Scene();
    scene2 = new Scene();
    scene3 = new Scene();
    scene4 = new Scene();
    scene5 = new Scene();
    scene6 = new Scene();
    scene7 = new Scene();

    createTransformationScene();
    createNightForestScene();
    createLoginScene();
    createSolarScene();
    createLightingScene();
    createForestScene();
    createClassroomScene();
    setScene(1);
}

void Application::createTransformationScene()
{
    auto first = std::make_shared<DrawableObject>(model1, shader1);
    auto firstTransformation = std::make_shared<CompositeTransformation>();
    firstTransformation->addTransformation(std::make_shared<Translation>(0.5f, 0.0f, 0.0f));
    firstTransformation->addTransformation(std::make_shared<Rotation>(glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    first->setTransformation(firstTransformation);
    scene1->addObject(first);

    auto second = std::make_shared<DrawableObject>(model1, shader1);
    auto secondTransformation = std::make_shared<CompositeTransformation>();
    secondTransformation->addTransformation(std::make_shared<Rotation>(glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    secondTransformation->addTransformation(std::make_shared<Translation>(0.5f, 0.0f, 0.0f));
    second->setTransformation(secondTransformation);
    scene1->addObject(second);
}

void Application::createForest(Scene* scene, ShaderProgram* shader)
{
    Material matte;
    matte.specular = glm::vec3(0.02f);
    matte.shininess = 8.0f;

    Material leaves;
    leaves.specular = glm::vec3(0.15f);
    leaves.shininess = 32.0f;

    auto ground = std::make_shared<DrawableObject>(groundModel, shader);
    ground->setMaterial(matte);
    ground->setColor(glm::vec3(0.1f, 0.3f, 0.1f));
    ground->setTransformation(std::make_shared<Scale>(30.0f, 1.0f, 30.0f));
    scene->addObject(ground);

    std::random_device random;
    std::mt19937 generator(random());
    std::uniform_real_distribution<float> treePosition(-20.0f, 20.0f);
    std::uniform_real_distribution<float> treeScale(0.7f, 1.15f);
    std::uniform_real_distribution<float> rotation(0.0f, glm::two_pi<float>());

    for (int i = 0; i < 74; i++)
    {
        auto tree = std::make_shared<DrawableObject>(treeModel, shader);
        tree->setMaterial(matte);
        auto transformation = std::make_shared<CompositeTransformation>();
        float x = treePosition(generator);
        float z = treePosition(generator);
        float scale = treeScale(generator);
        transformation->addTransformation(std::make_shared<Translation>(x, 0.0f, z));
        transformation->addTransformation(std::make_shared<Rotation>(rotation(generator), glm::vec3(0.0f, 1.0f, 0.0f)));
        transformation->addTransformation(std::make_shared<Scale>(scale, scale, scale));
        tree->setTransformation(transformation);
        tree->setColorMode(2);
        scene->addObject(tree);
    }

    std::uniform_real_distribution<float> bushPosition(-23.0f, 23.0f);
    std::uniform_real_distribution<float> bushScale(1.5f, 3.0f);

    for (int i = 0; i < 15; i++)
    {
        auto bush = std::make_shared<DrawableObject>(bushModel, shader);
        bush->setMaterial(leaves);
        auto transformation = std::make_shared<CompositeTransformation>();
        float scale = bushScale(generator);
        transformation->addTransformation(std::make_shared<Translation>(bushPosition(generator), 0.0f, bushPosition(generator)));
        transformation->addTransformation(std::make_shared<Rotation>(rotation(generator), glm::vec3(0.0f, 1.0f, 0.0f)));
        transformation->addTransformation(std::make_shared<Scale>(scale, scale, scale));
        bush->setTransformation(transformation);
        bush->setColor(glm::vec3(0.16f, 0.48f, 0.08f));
        scene->addObject(bush);
    }
}

void Application::addForestVegetation()
{
    Light light;
    light.position = glm::vec3(0.0f, 45.0f, 15.0f);
    light.linear = 0.0f;
    light.quadratic = 0.0f;
    scene6->setLight(light);

    dayForestMaterial.ambient = glm::vec3(0.23f);
    dayForestMaterial.specular = glm::vec3(0.02f);

    auto ground = std::make_shared<DrawableObject>(groundModel, phongShader);
    ground->setMaterial(dayForestMaterial);
    ground->setColor(glm::vec3(0.16f, 0.29f, 0.11f));
    ground->setTransformation(std::make_shared<Scale>(95.0f, 1.0f, 95.0f));
    scene6->addObject(ground);

    const int treeCount = 1000;
    const int grassCount = 10000;
    std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<float> position(-90.0f, 90.0f);
    std::uniform_real_distribution<float> rotation(0.0f, glm::two_pi<float>());
    std::uniform_real_distribution<float> treeScale(0.52f, 0.90f);
    std::uniform_real_distribution<float> bushScale(0.85f, 1.65f);
    std::vector<glm::mat4> trees;
    std::vector<glm::mat4> bushes;
    trees.reserve(treeCount);
    bushes.reserve(grassCount);

    while (trees.size() < treeCount)
    {
        float x = position(generator);
        float z = position(generator);
        if (glm::abs(x) < 12.0f && z > -10.0f && z < 45.0f)
            continue;

        glm::mat4 matrix = glm::translate(glm::mat4(1.0f), glm::vec3(x, 0.0f, z));
        matrix = glm::rotate(matrix, rotation(generator), glm::vec3(0.0f, 1.0f, 0.0f));
        trees.push_back(glm::scale(matrix, glm::vec3(treeScale(generator))));
    }

    for (int i = 0; i < grassCount; i++)
    {
        float x = position(generator);
        float z = position(generator);
        glm::mat4 matrix = glm::translate(glm::mat4(1.0f), glm::vec3(x, 0.0f, z));
        matrix = glm::rotate(matrix, rotation(generator), glm::vec3(0.0f, 1.0f, 0.0f));
        bushes.push_back(glm::scale(matrix, glm::vec3(bushScale(generator))));
    }

    treeModel->setInstances(trees);
    auto forest = std::make_shared<DrawableObject>(treeModel, instancedShader);
    forest->setColorMode(2);
    forest->setMaterial(dayForestMaterial);
    forest->setInstanced(true);
    scene6->addObject(forest);

    bushModel->setInstances(bushes);
    auto grass = std::make_shared<DrawableObject>(bushModel, instancedShader);
    grass->setColor(glm::vec3(0.24f, 0.55f, 0.08f));
    grass->setMaterial(dayForestMaterial);
    grass->setInstanced(true);
    scene6->addObject(grass);

    std::printf("Denni les: %zu stromu a %zu keru.\n", trees.size(), bushes.size());
}

void Application::createForestScene()
{
    addForestVegetation();
    addBezierFlight();

    glm::vec3 positions[] = {
        glm::vec3(-3.0f, 1.7f, 16.0f),
        glm::vec3(3.0f, 1.7f, 9.0f)
    };

    for (const glm::vec3& position : positions)
    {
        auto object = std::make_shared<DrawableObject>(clock, clockShader);
        auto transformation = std::make_shared<CompositeTransformation>();
        transformation->addTransformation(std::make_shared<Translation>(position.x, position.y, position.z));
        transformation->addTransformation(std::make_shared<Rotation>(glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
        transformation->addTransformation(std::make_shared<Scale>(-1.0f, 1.0f, 1.0f));
        object->setTransformation(transformation);
        scene6->addObject(object);
    }
}

void Application::createLoginScene()
{
    auto object = std::make_shared<DrawableObject>(loginModel, shader2);
    auto transformation = std::make_shared<CompositeTransformation>();

    loginTranslation = std::make_shared<Translation>(0.0f, 0.0f, 0.0f);
    loginRotationX = std::make_shared<Rotation>(0.0f, glm::vec3(1.0f, 0.0f, 0.0f));
    loginRotationY = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    loginRotationZ = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    loginScale = std::make_shared<Scale>(0.8f, 0.8f, 0.8f);

    transformation->addTransformation(loginTranslation);
    transformation->addTransformation(loginRotationX);
    transformation->addTransformation(loginRotationY);
    transformation->addTransformation(loginRotationZ);
    transformation->addTransformation(loginScale);
    object->setTransformation(transformation);
    scene3->addObject(object);
}

void Application::createSolarScene()
{
    auto sun = std::make_shared<DrawableObject>(sunModel, ambientShader);
    auto sunTransformation = std::make_shared<CompositeTransformation>();
    sunRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    sunTransformation->addTransformation(sunRotation);
    sunTransformation->addTransformation(std::make_shared<Scale>(0.45f, 0.45f, 0.45f));
    sun->setTransformation(sunTransformation);
    scene4->addObject(sun);

    auto earthOrbit = std::make_shared<CompositeTransformation>();
    earthOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    earthOrbit->addTransformation(earthOrbitRotation);
    earthOrbit->addTransformation(std::make_shared<Translation>(1.4f, 0.0f, 0.0f));

    auto earth = std::make_shared<DrawableObject>(earthModel, phongShader);
    auto earthTransformation = std::make_shared<CompositeTransformation>();
    earthSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    earthTransformation->addTransformation(earthOrbit);
    earthTransformation->addTransformation(earthSelfRotation);
    earthTransformation->addTransformation(std::make_shared<Scale>(0.22f, 0.22f, 0.22f));
    earth->setTransformation(earthTransformation);
    scene4->addObject(earth);

    auto moonOrbit = std::make_shared<CompositeTransformation>();
    moonOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    moonOrbit->addTransformation(moonOrbitRotation);
    moonOrbit->addTransformation(std::make_shared<Translation>(0.42f, 0.0f, 0.0f));

    auto moon = std::make_shared<DrawableObject>(moonModel, blinnShader);
    auto moonTransformation = std::make_shared<CompositeTransformation>();
    moonSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    moonTransformation->addTransformation(earthOrbit);
    moonTransformation->addTransformation(moonOrbit);
    moonTransformation->addTransformation(moonSelfRotation);
    moonTransformation->addTransformation(std::make_shared<Scale>(0.09f, 0.09f, 0.09f));
    moon->setTransformation(moonTransformation);
    Material moonMaterial;
    moonMaterial.ambient = glm::vec3(0.1f);
    moonMaterial.specular = glm::vec3(0.5f);
    moonMaterial.shininess = 64.0f;
    moon->setMaterial(moonMaterial);
    scene4->addObject(moon);

    auto airplane = std::make_shared<DrawableObject>(airplaneModel, phongShader);
    auto airplaneTransformation = std::make_shared<CompositeTransformation>();
    airplaneOrbitRotation = std::make_shared<Rotation>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
    airplaneSelfRotation = std::make_shared<Rotation>(0.0f, glm::vec3(1.0f, 0.0f, 0.0f));
    airplaneTransformation->addTransformation(airplaneOrbitRotation);
    airplaneTransformation->addTransformation(std::make_shared<Translation>(2.8f, 0.0f, 0.0f));
    airplaneTransformation->addTransformation(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    airplaneTransformation->addTransformation(std::make_shared<Rotation>(glm::radians(125.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
    airplaneTransformation->addTransformation(airplaneSelfRotation);
    airplaneTransformation->addTransformation(std::make_shared<Scale>(0.4f, 0.4f, 0.4f));
    airplane->setTransformation(airplaneTransformation);
    scene4->addObject(airplane);
}

void Application::createLightingScene()
{
    Light light;
    light.position = glm::vec3(0.0f, 0.0f, -3.0f);
    scene5->setLight(light);

    ShaderProgram* shaders[] = { ambientShader, lambertShader, phongShader, blinnShader };
    glm::vec3 positions[] = {
        glm::vec3(-0.9f,  0.75f, -3.0f),
        glm::vec3( 0.9f,  0.75f, -3.0f),
        glm::vec3(-0.9f, -0.75f, -3.0f),
        glm::vec3( 0.9f, -0.75f, -3.0f)
    };

    Material material;
    material.ambient = glm::vec3(0.1f);
    material.specular = glm::vec3(0.75f);

    for (int i = 0; i < 4; i++)
    {
        auto sphere = std::make_shared<DrawableObject>(sphereModel, shaders[i]);
        auto transformation = std::make_shared<CompositeTransformation>();
        transformation->addTransformation(std::make_shared<Translation>(positions[i].x, positions[i].y, positions[i].z));
        transformation->addTransformation(std::make_shared<Scale>(0.5f, 0.5f, 0.5f));
        sphere->setTransformation(transformation);
        sphere->setColor(glm::vec3(0.385f, 0.647f, 0.812f));
        sphere->setMaterial(material);
        scene5->addObject(sphere);
    }
}

void Application::addClassroomObject(Model* model, std::shared_ptr<Texture> texture,
    const glm::vec3& position, float rotation, float scale, ShaderProgram* shader)
{
    auto object = std::make_shared<DrawableObject>(model, shader ? shader : textureShader);
    object->setTexture(texture);

    auto transformation = std::make_shared<CompositeTransformation>();
    transformation->addTransformation(std::make_shared<Translation>(position.x, position.y, position.z));
    transformation->addTransformation(std::make_shared<Rotation>(glm::radians(rotation), glm::vec3(0.0f, 1.0f, 0.0f)));
    transformation->addTransformation(std::make_shared<Scale>(scale, scale, scale));
    object->setTransformation(transformation);
    scene7->addObject(object);
}

void Application::createNightForestScene()
{
    createForest(scene2, multiPhongShader);

    Light moonlight;
    moonlight.type = LightType::Directional;
    moonlight.direction = glm::vec3(-0.5f, -1.0f, -0.3f);
    moonlight.color = glm::vec3(0.1f, 0.1f, 0.1f);
    scene2->addLight(moonlight);

    Light flashlight;
    flashlight.type = LightType::Spot;
    flashlight.color = glm::vec3(1.0f);
    scene2->addLight(flashlight);

    std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<float> randomX(-8.0f, 8.0f);
    std::uniform_real_distribution<float> randomY(1.0f, 3.0f);
    std::uniform_real_distribution<float> randomZ(3.0f, 18.0f);

    for (int i = 0; i < 8; i++)
    {
        Light light;
        light.position = glm::vec3(
            randomX(generator),
            randomY(generator),
            randomZ(generator)
        );
        light.color = glm::vec3(3.0f, 4.0f, 0.7f);
        light.linear = 0.7f;
        light.quadratic = 1.8f;
        scene2->addLight(light);

        auto translation = std::make_shared<Translation>(
            light.position.x, light.position.y, light.position.z
        );

        auto transformation =
            std::make_shared<CompositeTransformation>();
        transformation->addTransformation(translation);
        transformation->addTransformation(
            std::make_shared<Scale>(0.08f, 0.08f, 0.08f)
        );

        auto object =
            std::make_shared<DrawableObject>(sphereModel, ambientShader);
        object->setTransformation(transformation);
        object->setColor(glm::vec3(0.8f, 1.0f, 0.2f));
        scene2->addObject(object);

        fireflies.push_back({
            i + 2, light.position, light.position, translation
            });
    }
}

void Application::createClassroomScene()
{
    auto classroomTexture = std::make_shared<Texture>("Textures/EB408/classroom.png");
    auto doorTexture = std::make_shared<Texture>("Textures/EB408/door.png");
    auto boardTexture = std::make_shared<Texture>("Textures/EB408/whiteboard.png");
    auto tableTexture = std::make_shared<Texture>("Textures/EB408/table.png");
    auto chairTexture = std::make_shared<Texture>("Textures/EB408/chair.png");
    auto shrekTexture = std::make_shared<Texture>("Textures/Characters/shrek.png");

    scene7->setSkybox(std::make_shared<Skybox>(skyboxShader, "Textures/Skybox"));
    addClassroomObject(classroomModel, classroomTexture, glm::vec3(0.0f));
    addClassroomObject(whiteboardModel, boardTexture, glm::vec3(-3.75f, 0.0f, 4.0f));
    addClassroomObject(doorModel, doorTexture, glm::vec3(-2.45f, 0.006f, 7.75f));
    addClassroomObject(shrekModel, shrekTexture, glm::vec3(-2.8f, 0.008f, 6.65f), 135.0f, 0.85f);

    const float rowStartZ[] = { 1.07f, 1.09f, 1.12f };

    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            float x = -1.3f + row * 1.5f;
            float z = rowStartZ[row] + column * 1.8f;
            addClassroomObject(tableModel, tableTexture, glm::vec3(x, 0.0f, z), 90.0f);
            addClassroomObject(chairModel, chairTexture, glm::vec3(x + 0.7f, 0.006f, z - 0.4f), -90.0f);
            addClassroomObject(chairModel, chairTexture, glm::vec3(x + 0.7f, 0.006f, z + 0.4f), -90.0f);
            addClassroomObject(monitorModel, nullptr, glm::vec3(x - 0.15f, 0.67f, z - 0.4f), 90.0f, 1.0f, ambientShader);
            addClassroomObject(monitorModel, nullptr, glm::vec3(x - 0.15f, 0.67f, z + 0.4f), 90.0f, 1.0f, ambientShader);
        }
    }
}

void Application::updateFireflies(float deltaTime)
{
    static std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<float> randomX(-8.0f, 8.0f);
    std::uniform_real_distribution<float> randomY(1.0f, 3.0f);
    std::uniform_real_distribution<float> randomZ(3.0f, 18.0f);

    for (FireflyState& firefly : fireflies)
    {
        glm::vec3 offset = firefly.targetPosition - firefly.position;
        float distance = glm::length(offset);

        if (distance < 0.05f)
        {
            firefly.targetPosition = glm::vec3(
                randomX(generator),
                randomY(generator),
                randomZ(generator)
            );
            continue;
        }

        float step = glm::min(0.6f * deltaTime, distance);
        firefly.position += (offset / distance) * step;

        scene2->getLight(firefly.lightIndex).position =
            firefly.position;

        firefly.translation->setTranslation(
            firefly.position.x,
            firefly.position.y,
            firefly.position.z
        );
    }
}
