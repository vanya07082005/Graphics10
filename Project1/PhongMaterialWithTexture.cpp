#include "PhongMaterialWithTexture.h"
#include "Texture.h"
#include <fstream>
#include <sstream>
#include <iostream>

PhongMaterialWithTexture::PhongMaterialWithTexture()
    : ambient(0.2f, 0.2f, 0.2f, 1.0f),
    diffuse(0.8f, 0.8f, 0.8f, 1.0f),
    specular(0.0f, 0.0f, 0.0f, 1.0f),
    emission(0.0f, 0.0f, 0.0f, 1.0f),
    shininess(0.0f),
    texture(nullptr)
{
}

void PhongMaterialWithTexture::setAmbient(glm::vec4 color) { ambient = color; }
void PhongMaterialWithTexture::setDiffuse(glm::vec4 color) { diffuse = color; }
void PhongMaterialWithTexture::setSpecular(glm::vec4 color) { specular = color; }
void PhongMaterialWithTexture::setEmission(glm::vec4 color) { emission = color; }
void PhongMaterialWithTexture::setShininess(float p) { shininess = p; }
void PhongMaterialWithTexture::setTexture(std::shared_ptr<Texture> texture_) { texture = texture_; }

void PhongMaterialWithTexture::load(std::string filename)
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

void PhongMaterialWithTexture::apply()
{
    glMaterialfv(GL_FRONT, GL_AMBIENT, glm::value_ptr(ambient));
    glMaterialfv(GL_FRONT, GL_DIFFUSE, glm::value_ptr(diffuse));
    glMaterialfv(GL_FRONT, GL_SPECULAR, glm::value_ptr(specular));
    glMaterialfv(GL_FRONT, GL_EMISSION, glm::value_ptr(emission));
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);

    if (texture != nullptr) {
        glActiveTexture(GL_TEXTURE0);
        glEnable(GL_TEXTURE_2D);
        texture->apply();
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }
    else {
        Texture::disableAll();
    }
}