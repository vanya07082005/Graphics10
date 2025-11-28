#pragma once
#include "includer.h"
#include "Material.h"
#include "Mesh.h"
#include <memory>

class GraphicObject
{
public:
    GraphicObject();
    void setPosition(glm::vec3 position);
    glm::vec3 getPosition();
    void setAngle(float grad);
    float getAngle();
    void setMaterial(std::shared_ptr<Material> material);
    void setMesh(std::shared_ptr<Mesh> mesh);
    void draw();

private:
    glm::vec3 position;
    float angle;
    GLfloat modelMatrix[16];
    std::shared_ptr<Material> material;
    std::shared_ptr<Mesh> mesh;
    void recalculateModelMatrix();
};