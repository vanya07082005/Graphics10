#include "PhongMaterial.h"
#include "Texture.h"
#include <fstream>
#include <sstream>
#include <iostream>

PhongMaterial::PhongMaterial()
    : ambient(0.2f, 0.2f, 0.2f, 1.0f),
    diffuse(0.8f, 0.8f, 0.8f, 1.0f),
    specular(0.0f, 0.0f, 0.0f, 1.0f),
    emission(0.0f, 0.0f, 0.0f, 1.0f),
    shininess(0.0f)
{
}

void PhongMaterial::setAmbient(glm::vec4 color) { ambient = color; }
void PhongMaterial::setDiffuse(glm::vec4 color) { diffuse = color; }
void PhongMaterial::setSpecular(glm::vec4 color) { specular = color; }
void PhongMaterial::setEmission(glm::vec4 color) { emission = color; }
void PhongMaterial::setShininess(float p) { shininess = p; }

void PhongMaterial::load(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open material file: " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string key;
        iss >> key;

        if (key == "diffuse") {
            float r, g, b, a;
            iss >> r >> g >> b >> a;
            diffuse = glm::vec4(r, g, b, a);
        }
        else if (key == "ambient") {
            float r, g, b, a;
            iss >> r >> g >> b >> a;
            ambient = glm::vec4(r, g, b, a);
        }
        else if (key == "specular") {
            float r, g, b, a;
            iss >> r >> g >> b >> a;
            specular = glm::vec4(r, g, b, a);
        }
        else if (key == "emission") {
            float r, g, b, a;
            iss >> r >> g >> b >> a;
            emission = glm::vec4(r, g, b, a);
        }
        else if (key == "shininess") {
            iss >> shininess;
        }
    }
    file.close();
}

void PhongMaterial::apply()
{
    Texture::disableAll();
    glMaterialfv(GL_FRONT, GL_AMBIENT, glm::value_ptr(ambient));
    glMaterialfv(GL_FRONT, GL_DIFFUSE, glm::value_ptr(diffuse));
    glMaterialfv(GL_FRONT, GL_SPECULAR, glm::value_ptr(specular));
    glMaterialfv(GL_FRONT, GL_EMISSION, glm::value_ptr(emission));
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);
}