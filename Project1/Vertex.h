#pragma once

#include "includer.h"
//Описание формата одной вершины 3D-модели
struct Vertex
{
    GLfloat coord[3];    // x,y,z - позиция вершины в пространстве
    GLfloat normal[3];   // nx,ny,nz - вектор нормали для освещения
    GLfloat texCoord[2]; // u,v - координаты текстуры
};