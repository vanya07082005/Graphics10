#pragma once
#include "includer.h"
#include "MoveDirection.h"
#include "GameObject.h"

// Функции симуляции
float getSimulationTime();
void cameraSimulation(float simulationTime);
void gameObjectsSimulation(float simulationTime);
void movePlayer();
void simulation();

// Функции симуляции монстров
void monstersSimulation(float simulationTime);
void moveMonster(std::shared_ptr<GameObject> monster);
bool isCellFreeForMonster(int x, int y);
void initRandom();

// Функции для работы с бомбой
void bombSimulation(float simulationTime);
void placeBomb();
void explodeBomb();
void checkBombExplosion();
void destroyObjectInDirection(int bombX, int bombY, int dirX, int dirY);
bool isCellBlocked(int x, int y);
void bombSimulation(float simulationTime);  
