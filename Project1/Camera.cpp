#pragma once

#include "Camera.h"

using namespace glm;
using namespace std;

Camera::Camera() {

}
Camera::Camera(glm::vec3 position) {
	setPosition(position);
}
Camera::Camera(float x, float y, float z) {
	setPosition(vec3(x, y, z));
}

void Camera::setPosition(glm::vec3 position) {
	this->position = position;
	r = length(position);

	// Правильный расчет вертикального угла
	angleY = degrees(asin(position.y / r));

	// Правильный расчет горизонтального угла (atan2 учитывает квадранты)
	angleX = degrees(atan2(position.z, position.x));

	// Корректировка углов
	if (angleX < 0.0) angleX += 360.0;
	if (angleY > 85.0) angleY = 85.0;
	if (angleY < -85.0) angleY = -85.0;
}
glm::vec3 Camera::getPosition() {
	return position;
}

void Camera::rotateLeftRight(float degree) {
	angleX += degree;
	if (angleX >= 360.0) angleX -= 360.0;
	if (angleX < 0.0) angleX += 360.0;
	recalculatePosition();
}
void Camera::rotateUpDown(float degree) {
	angleY += degree;
	if (angleY > 85.0) angleY = 85.0;
	if (angleY < 5.0) angleY = 5.0;
	recalculatePosition();
}
void Camera::zoomInOut(float distance) {
	r -= distance;
	if (r < 1) r = 1;
	if (r > 100) r = 100;
	recalculatePosition();
}

void Camera::apply() {
	gluLookAt(position.x, position.y, position.z,
		target.x, target.y, target.z,
		0.0f, 1.0f, 0.0f);
}

void Camera::recalculatePosition() {
	float ax = glm::radians(angleX);
	float ay = glm::radians(angleY);
	position.x = r * cos(ay) * cos(ax);
	position.y = r * sin(ay);
	position.z = r * cos(ay) * sin(ax);

}
