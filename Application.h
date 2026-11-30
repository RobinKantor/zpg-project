/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <memory>
#include <vector>

#include "Camera.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Material.h"
#include "Scene.h"
#include "CompositeTransformation.h"
#include "Translation.h"
#include "Rotation.h"
#include "Scale.h"
#include "BezierTransformation.h"


enum class ClickMode { Pick, Insert, Move };

struct FireflyState
{
    int lightIndex;
    glm::vec3 position;
    glm::vec3 targetPosition;
    std::shared_ptr<Translation> translation;
};

class Application
{
private:
    GLFWwindow* window = nullptr;
    Camera camera;

    ShaderProgram* shader1 = nullptr;
    ShaderProgram* shader2 = nullptr;
    ShaderProgram* clockShader = nullptr;
    ShaderProgram* ambientShader = nullptr;
    ShaderProgram* lambertShader = nullptr;
    ShaderProgram* phongShader = nullptr;
    ShaderProgram* blinnShader = nullptr;
    ShaderProgram* textureShader = nullptr;
    ShaderProgram* skyboxShader = nullptr;
    ShaderProgram* multiPhongShader = nullptr;
    ShaderProgram* instancedShader = nullptr;

    Model* model1 = nullptr;
    Model* sphereModel = nullptr;
    Model* treeModel = nullptr;
    Model* bushModel = nullptr;
    Model* loginModel = nullptr;
    Model* earthModel = nullptr;
    Model* sunModel = nullptr;
    Model* moonModel = nullptr;
    Model* clock = nullptr;
    Model* groundModel = nullptr;
    Model* airplaneModel = nullptr;
    Model* classroomModel = nullptr;
    Model* doorModel = nullptr;
    Model* whiteboardModel = nullptr;
    Model* tableModel = nullptr;
    Model* chairModel = nullptr;
    Model* shrekModel = nullptr;
    Model* monitorModel = nullptr;

    Scene* scene1 = nullptr;
    Scene* scene2 = nullptr;
    Scene* scene3 = nullptr;
    Scene* scene4 = nullptr;
    Scene* scene5 = nullptr;
    Scene* scene6 = nullptr;
    Scene* scene7 = nullptr;
    Scene* activeScene = nullptr;
    int activeSceneNumber = 0;

    std::shared_ptr<Translation> loginTranslation;
    std::shared_ptr<Rotation> loginRotationX;
    std::shared_ptr<Rotation> loginRotationY;
    std::shared_ptr<Rotation> loginRotationZ;
    std::shared_ptr<Scale> loginScale;

    std::shared_ptr<Rotation> sunRotation;
    std::shared_ptr<Rotation> earthOrbitRotation;
    std::shared_ptr<Rotation> earthSelfRotation;
    std::shared_ptr<Rotation> moonOrbitRotation;
    std::shared_ptr<Rotation> moonSelfRotation;
    std::shared_ptr<Rotation> airplaneOrbitRotation;
    std::shared_ptr<Rotation> airplaneSelfRotation;

    float moveX = 0.0f;
    float moveY = 0.0f;
    float moveZ = 0.0f;
    float objectScale = 0.8f;
    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    bool mouseCaptured = false;
    bool firstMouse = true;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    bool hasMoveStart = false;
    glm::vec3 moveStart{ 0.0f };
    glm::vec3 moveEnd{ 0.0f };
    std::shared_ptr<Translation> movingTranslation;
    int movingObjectID = 0;
    double moveStartTime = 0.0;

    bool flashlightEnabled = true;
    std::vector<FireflyState> fireflies;
    int spotFalloff = 2;

    std::shared_ptr<BezierTransformation> bezierMovement;
    std::vector<std::shared_ptr<DrawableObject>> controlPoints;
    std::vector<std::shared_ptr<Translation>> controlTranslations;
    int selectedControlPoint = 0;
    bool bezierSpline = true;

    void setScene(int number);
    void createTransformationScene();
    void createForestScene();
    void createForest(Scene* scene, ShaderProgram* shader);
    void createLoginScene();
    void createSolarScene();
    void createNightForestScene();
    void createLightingScene();
    void createClassroomScene();
    void addForestVegetation();
    void addBezierFlight();
    void updateBezierGeometry();
    void bezierKey(int key);
    void addClassroomObject(Model* model, std::shared_ptr<Texture> texture,
        const glm::vec3& position, float rotation = 0.0f, float scale = 1.0f, ShaderProgram* shader = nullptr);
    void drawLogin();
    void resetCamera();
    void processInput(float deltaTime);
    bool keyPressed(int key) const;
    void updateClock();
    static void framebufferCallback(GLFWwindow* window, int width, int height);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void scrollCallback(GLFWwindow* window, double xOffset, double yOffset);
    void readPick();
    ClickMode clickMode = ClickMode::Pick;
    Material dayForestMaterial;
    void updateFireflies(float deltaTime);

public:
    ~Application();
    void initialization();
    void createShaders();
    void createModels();
    void createScenes();
    void run();
};
