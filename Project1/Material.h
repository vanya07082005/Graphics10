#pragma once
#include "includer.h"

// БАЗОВЫЙ КЛАСС ДЛЯ ВСЕХ МАТЕРИАЛОВ
class Material
{
public:
    // "применение" материала - чисто виртуальный метод
    virtual void apply(void) = 0;

    // Виртуальный деструктор для корректного удаления дочерних объектов
    virtual ~Material() = default;

    // Добавляем виртуальные методы для установки параметров
    virtual void setAmbient(glm::vec4 color) = 0;
    virtual void setDiffuse(glm::vec4 color) = 0;
    virtual void setSpecular(glm::vec4 color) = 0;
    virtual void setEmission(glm::vec4 color) = 0;
    virtual void setShininess(float p) = 0;
};