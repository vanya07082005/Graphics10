#include "Mesh.h"
#include <algorithm>
#include <map>
#include <cstddef>  // для offsetof
using namespace std;

Mesh::Mesh()
    : indexCount(0)
{
    // Инициализируем буферы нулевыми значениями
    bufferIds[0] = 0;
    bufferIds[1] = 0;
}

Mesh::~Mesh()
{
    // Освобождаем буферы OpenGL при уничтожении объекта
    if (bufferIds[0] != 0) {
        glDeleteBuffers(1, &bufferIds[0]);
    }
    if (bufferIds[1] != 0) {
        glDeleteBuffers(1, &bufferIds[1]);
    }
}

void Mesh::load(std::string filename)
{
    vector<glm::vec3> v;  // геометрические координаты
    vector<glm::vec3> n;  // нормали
    vector<glm::vec2> t;  // текстурные координаты

    // Временные массивы для загрузки данных
    vector<Vertex> vertices;
    vector<GLuint> indices;

    // Карта для отображения вершин на их индексы
    map<string, unsigned int> vertexToIndexMap;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Cannot open mesh file: " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string type;
        iss >> type;

        if (type == "v") {
            float x, y, z;
            iss >> x >> y >> z;
            v.push_back(glm::vec3(x, y, z));
        }
        else if (type == "vn") {
            float x, y, z;
            iss >> x >> y >> z;
            n.push_back(glm::vec3(x, y, z));
        }
        else if (type == "vt") {
            float u, v_val;
            iss >> u >> v_val;
            t.push_back(glm::vec2(u, v_val));
        }
        else if (type == "f") {
            // Обрабатываем полигон (треугольник)
            for (int i = 0; i < 3; ++i) {
                string faceData;
                iss >> faceData;

                // Создаем ключ для вершины
                string key = faceData;

                // Проверяем, есть ли уже такая вершина
                auto it = vertexToIndexMap.find(key);
                if (it != vertexToIndexMap.end()) {
                    // Вершина уже есть - используем существующий индекс
                    indices.push_back(it->second);
                }
                else {
                    // Новая вершина - создаем и добавляем
                    Vertex vertex;

                    // Разбираем данные вида v/vt/vn
                    replace(faceData.begin(), faceData.end(), '/', ' ');
                    istringstream faceIss(faceData);

                    int vIndex, tIndex, nIndex;
                    faceIss >> vIndex >> tIndex >> nIndex;

                    // Заполняем вершину (индексы в OBJ начинаются с 1)
                    if (vIndex - 1 < v.size()) {
                        vertex.coord[0] = v[vIndex - 1].x;
                        vertex.coord[1] = v[vIndex - 1].y;
                        vertex.coord[2] = v[vIndex - 1].z;
                    }

                    if (tIndex - 1 < t.size()) {
                        vertex.texCoord[0] = t[tIndex - 1].x;
                        vertex.texCoord[1] = t[tIndex - 1].y;
                    }

                    if (nIndex - 1 < n.size()) {
                        vertex.normal[0] = n[nIndex - 1].x;
                        vertex.normal[1] = n[nIndex - 1].y;
                        vertex.normal[2] = n[nIndex - 1].z;
                    }

                    // Добавляем вершину и запоминаем ее индекс
                    unsigned int newIndex = vertices.size();
                    vertices.push_back(vertex);
                    vertexToIndexMap[key] = newIndex;
                    indices.push_back(newIndex);
                }
            }
        }
    }
    file.close();

    // Сохраняем количество индексов для отрисовки
    indexCount = indices.size();

    // ===== ЭТАП ЗАГРУЗКИ ДАННЫХ В БУФЕРЫ OPENGL =====

    // 1. Генерируем буферы
    glGenBuffers(2, bufferIds);

    // 2. Загружаем данные вершин в буфер вершин
    glBindBuffer(GL_ARRAY_BUFFER, bufferIds[0]);
    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW);

    // 3. Загружаем данные индексов в буфер индексов
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferIds[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(GLuint),
        indices.data(),
        GL_STATIC_DRAW);

    // 4. Отвязываем буферы
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    cout << "Loaded mesh from " << filename << ": "
        << vertices.size() << " vertices, "
        << indices.size() << " indices" << endl;
    cout << "VBO created: vertex buffer=" << bufferIds[0]
        << ", index buffer=" << bufferIds[1] << endl;
}

void Mesh::draw()
{
    if (indexCount == 0) return;

    // ===== ЭТАП ИСПОЛЬЗОВАНИЯ БУФЕРОВ ДЛЯ ОТРИСОВКИ =====

    // 1. Включаем вершинные массивы
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    // 2. Выбираем буфер вершин
    glBindBuffer(GL_ARRAY_BUFFER, bufferIds[0]);

    // 3. Указываем расположение данных в буфере вершин
    glVertexPointer(3, GL_FLOAT, sizeof(Vertex),
        (void*)offsetof(Vertex, coord));
    glNormalPointer(GL_FLOAT, sizeof(Vertex),
        (void*)offsetof(Vertex, normal));
    glTexCoordPointer(2, GL_FLOAT, sizeof(Vertex),
        (void*)offsetof(Vertex, texCoord));

    // 4. Выбираем буфер индексов
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferIds[1]);

    // 5. Выводим полигоны с использованием буфера индексов
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);

    // 6. Отвязываем буферы и отключаем массивы
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
}