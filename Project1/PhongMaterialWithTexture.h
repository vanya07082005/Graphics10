#pragma once
#include "includer.h"
#include "Material.h"
#include <memory>

// Предварительное объявление
class Texture;

// КЛАСС ДЛЯ РАБОТЫ С МАТЕРИАЛОМ (с текстурой)
class PhongMaterialWithTexture : public Material
{
public:
    PhongMaterialWithTexture();
    void setAmbient(glm::vec4 color) override;
    void setDiffuse(glm::vec4 color) override;
    void setSpecular(glm::vec4 color) override;
    void setEmission(glm::vec4 color) override;
    void setShininess(float p) override;
    void setTexture(std::shared_ptr<Texture> texture);
    void load(std::string filename);
    void apply() override;

private:
    glm::vec4 ambient;
    glm::vec4 diffuse;
    glm::vec4 specular;
    glm::vec4 emission;
    float shininess;
    std::shared_ptr<Texture> texture;
};