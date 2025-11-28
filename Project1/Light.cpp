#include "Light.h"

Light::Light()
    : position(20.0f, 20.0f, 15.0f, 1.0f),
    ambient(0.2f, 0.2f, 0.2f, 1.0f),
    diffuse(1.0f, 1.0f, 1.0f, 1.0f),
    specular(1.0f, 1.0f, 1.0f, 1.0f)
{
}

Light::Light(glm::vec3 position)
    : position(position.x, position.y, position.z, 1.0f),
    ambient(0.2f, 0.2f, 0.2f, 1.0f),
    diffuse(1.0f, 1.0f, 1.0f, 1.0f),
    specular(1.0f, 1.0f, 1.0f, 1.0f)
{
}

Light::Light(float x, float y, float z)
    : position(x, y, z, 1.0f),
    ambient(0.2f, 0.2f, 0.2f, 1.0f),
    diffuse(1.0f, 1.0f, 1.0f, 1.0f),
    specular(1.0f, 1.0f, 1.0f, 1.0f)
{
}

void Light::setPosition(glm::vec3 position)
{
    this->position = glm::vec4(position, 1.0f);
}

void Light::setAmbient(glm::vec4 color)
{
    this->ambient = color;
}

void Light::setDiffuse(glm::vec4 color)
{
    this->diffuse = color;
}

void Light::setSpecular(glm::vec4 color)
{
    this->specular = color;
}

void Light::apply(GLenum lightNumber)
{
    glEnable(lightNumber);
    glLightfv(lightNumber, GL_POSITION, glm::value_ptr(position));
    glLightfv(lightNumber, GL_AMBIENT, glm::value_ptr(ambient));
    glLightfv(lightNumber, GL_DIFFUSE, glm::value_ptr(diffuse));
    glLightfv(lightNumber, GL_SPECULAR, glm::value_ptr(specular));
}