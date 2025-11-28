#pragma once
#include "includer.h"
#include "Vertex.h"

class Mesh
{
public:
    Mesh();
    ~Mesh();  //  деструктор для очистки буферов

    void load(std::string filename);
    void draw();

private:
    // Убираем векторы вершин и индексов - они теперь в буферах OpenGL
    GLuint bufferIds[2];  // [0] - буфер вершин, [1] - буфер индексов
    int indexCount;       // количество индексов для отрисовки
};