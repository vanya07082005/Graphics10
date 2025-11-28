#pragma once
#include "includer.h"
#include "Material.h"

// ÊËÀÑÑ ÄËß ĞÀÁÎÒÛ Ñ ÌÀÒÅĞÈÀËÎÌ (áåç òåêñòóğû)
class PhongMaterial : public Material
{
public:
    PhongMaterial();
    void setAmbient(glm::vec4 color) override;
    void setDiffuse(glm::vec4 color) override;
    void setSpecular(glm::vec4 color) override;
    void setEmission(glm::vec4 color) override;
    void setShininess(float p) override;
    void load(std::string filename);
    void apply() override;

private:
    glm::vec4 ambient;
    glm::vec4 diffuse;
    glm::vec4 specular;
    glm::vec4 emission;
    float shininess;
};