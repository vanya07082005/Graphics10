#include "GraphicObject.h"

GraphicObject::GraphicObject()
    : position(0.0, 0.0, 0.0),
    angle(0.0f),
    material(nullptr),
    mesh(nullptr)
{
    // Инициализируем модельную матрицу единичной
    glm::mat4 I = glm::mat4(1.0);
    const float* p = glm::value_ptr(I);
    for (int i = 0; i < 16; ++i) modelMatrix[i] = p[i];
}

void GraphicObject::setPosition(glm::vec3 pos)
{
    position = pos;
    recalculateModelMatrix();
}

glm::vec3 GraphicObject::getPosition()
{
    return position;
}

void GraphicObject::setAngle(float grad)
{
    angle = grad;
    recalculateModelMatrix();
}

float GraphicObject::getAngle()
{
    return angle;
}

void GraphicObject::setMaterial(std::shared_ptr<Material> material_)
{
    material = material_;
}

void GraphicObject::setMesh(std::shared_ptr<Mesh> mesh_)
{
    mesh = mesh_;
}

void GraphicObject::recalculateModelMatrix()
{
    modelMatrix[12] = position[0];
    modelMatrix[13] = position[1];
    modelMatrix[14] = position[2];

    float radians = glm::radians(-angle);

    modelMatrix[0] = glm::cos(radians);
    modelMatrix[2] = -glm::sin(radians);
    modelMatrix[5] = 1;
    modelMatrix[8] = glm::sin(radians);
    modelMatrix[10] = glm::cos(radians);
}

void GraphicObject::draw()
{
    glPushMatrix();
    glMultMatrixf(modelMatrix);

    if (material != nullptr) {
        material->apply();  // Полиморфный вызов!
    }

    if (mesh != nullptr) {
        mesh->draw();
    }
    else {
        glutSolidTeapot(1.0);
    }

    glPopMatrix();
}