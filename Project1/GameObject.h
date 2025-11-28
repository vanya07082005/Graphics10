#pragma once
#include "GraphicObject.h"  // Теперь подключаем отдельный файл
#include <glm/glm.hpp>
#include "MoveDirection.h"

class GameObject
{
public:
    GameObject();
    void setGraphicObject(const GraphicObject& graphicObject);
    void setPosition(int x, int y);
    void setPosition(glm::ivec2 position);
    glm::ivec2 getPosition();
    void move(MoveDirection direction, float speed = 3.0f);
    bool isMoving();
    void simulate(float sec);
    void draw();

private:
    GraphicObject graphicObject;
    glm::ivec2 position;
    MoveDirection sost;
    float progress;
    float speed;
};