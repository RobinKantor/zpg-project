/**
 * @author Robin Kantor
 * @login KAN0310
 */

#pragma once

#include <vector>
#include <memory>

#include "DrawableObject.h"
#include "Light.h"
#include "Skybox.h"


class Scene
{
private:
    int nextObjectID = 1;
    std::vector<std::shared_ptr<DrawableObject>> objects;
    Light light;
    std::shared_ptr<Skybox> skybox;
    std::vector<Light> lights;

public:
    void addObject(std::shared_ptr<DrawableObject> object);
    void removeObject(int id);
    void setLight(const Light& light);
    void setSkybox(std::shared_ptr<Skybox> skybox);
    void addLight(const Light& light);
    Light& getLight(int index);
    const std::vector<Light>& getLights() const;

    void draw();
};
