#pragma once
#include "includer.h"
#include "Camera.h"
#include "GraphicObject.h"
#include "Light.h"
#include "PhongMaterial.h"
#include "Mesh.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "MoveDirection.h"

// Карта проходимости
extern int passabilityMap[21][21];

// Фабрика игровых объектов
extern GameObjectFactory gameObjectFactory;

// Игровые объекты
extern std::shared_ptr<GameObject> mapObjects[21][21];
extern std::shared_ptr<GameObject> player;
extern std::vector<std::shared_ptr<GameObject>> monsters;

// Бомба
extern std::shared_ptr<GameObject> bomb;
extern float bombTimer;
extern bool bombPlaced;

// Графический объект для плоскости
extern GraphicObject planeGraphicObject;

// Камера и свет
extern Camera camera;
extern Light light;

void initData();

// Текстура для плоскости
extern Texture planeTexture;

