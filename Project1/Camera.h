#pragma once

#include "includer.h"

class Camera
{
public:
	// конструкторы
	Camera();
	Camera(glm::vec3 position);
	Camera(float x, float y, float z);
	// установка и получение позиции камеры
	void setPosition(glm::vec3 position);
	glm::vec3 getPosition();
	//функции для перемещения камеры
	void rotateLeftRight(float degree);
	void rotateUpDown(float degree);
	void zoomInOut(float distance);
	// функция для установки матрицы камеры
	void apply();
private:
	// перерасчет позиции камеры после поворотов
	void recalculatePosition();
private:
	// радиус и углы поворота
	float r;
	float angleX;
	float angleY;
	// позиция камеры
	glm::vec3 position;

	const glm::vec3 target = glm::vec3(0.0f, 0.0f, 0.0f);
};