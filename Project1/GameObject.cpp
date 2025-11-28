#include "GameObject.h"  // Подключаем заголовочный файл класса GameObject
using namespace glm;     // Используем пространство имен математической библиотеки GLM

// Конструктор класса GameObject - инициализирует все поля значениями по умолчанию
GameObject::GameObject()
    : position(0, 0),           // Инициализируем логические координаты (0, 0)
    sost(MoveDirection::STOP),  // Инициализируем состояние как "остановлен"
    progress(0.0f),             // Инициализируем прогресс перемещения как 0%
    speed(3.0f)                 // Инициализируем скорость перемещения как 3 клетки в секунду
{}

// Метод для установки графического объекта
void GameObject::setGraphicObject(const GraphicObject& graphicObject)
{
    this->graphicObject = graphicObject;  // Копируем переданный графический объект в поле класса
}

// Метод для установки позиции объекта по отдельным координатам
void GameObject::setPosition(int x, int y)
{
    position = ivec2(x, y);  // Сохраняем логические координаты как двумерный вектор

    // Преобразуем логические координаты в графические (мировые)
    float worldX = (x - 10) * 1.0f;  // Преобразуем X: из диапазона [0,20] в [-10,10]
    float worldZ = (y - 10) * 1.0f;  // Преобразуем Y: из диапазона [0,20] в [-10,10] (используется как Z в 3D)
    graphicObject.setPosition(vec3(worldX, 0.5f, worldZ));  // Устанавливаем позицию графического объекта в мире
}

// Перегруженный метод для установки позиции объекта через вектор
void GameObject::setPosition(ivec2 position)
{
    setPosition(position.x, position.y);  // Вызываем основную версию метода с координатами X и Y
}

// Метод для получения текущих логических координат объекта
ivec2 GameObject::getPosition()
{
    return position;  // Возвращаем текущие логические координаты
}

// Метод для начала движения объекта в заданном направлении
void GameObject::move(MoveDirection direction, float speed)
{
    if (isMoving()) return;  // Если объект уже движется, игнорируем команду

    this->sost = direction;   // Устанавливаем направление движения
    this->speed = speed;      // Устанавливаем скорость движения
    this->progress = 0.0f;    // Сбрасываем прогресс перемещения в 0%

    // Сразу обновляем логические координаты согласно выбранному направлению
    switch (direction) {
    case MoveDirection::LEFT:  position.x--; break;   // Движение влево: уменьшаем X координату
    case MoveDirection::RIGHT: position.x++; break;   // Движение вправо: увеличиваем X координату
    case MoveDirection::UP:    position.y--; break;   // Движение вверх: уменьшаем Y координату
    case MoveDirection::DOWN:  position.y++; break;   // Движение вниз: увеличиваем Y координату
    default: break;            // Для STOP ничего не делаем
    }
}

// Метод для проверки, движется ли объект в данный момент
bool GameObject::isMoving()
{
    return sost != MoveDirection::STOP;  // Возвращаем true, если состояние не "остановлен"
}

// Основной метод симуляции объекта - вызывается каждый кадр для плавного перемещения
void GameObject::simulate(float sec)
{
    if (!isMoving()) return;  // Если объект не движется, выходим из метода

    // Увеличиваем прогресс перемещения на основе времени и скорости
    progress += speed * sec;  // progress увеличивается от 0.0 до 1.0 за время 1/speed секунд

    // Проверяем, завершено ли перемещение
    if (progress >= 1.0f) {
        // Перемещение завершено
        progress = 1.0f;                   // Фиксируем прогресс как 100%
        sost = MoveDirection::STOP;        // Устанавливаем состояние "остановлен"

        // Устанавливаем финальную позицию графического объекта
        float worldX = (position.x - 10) * 1.0f;  // Преобразуем конечную X координату
        float worldZ = (position.y - 10) * 1.0f;  // Преобразуем конечную Y координату
        graphicObject.setPosition(vec3(worldX, 0.5f, worldZ));  // Устанавливаем финальную позицию
    }
    else {
        // Перемещение еще не завершено - вычисляем промежуточную позицию

        // Определяем стартовую позицию на основе текущего направления движения
        ivec2 startPos;  // Логические координаты начальной позиции
        switch (sost) {
        case MoveDirection::LEFT:  startPos = ivec2(position.x + 1, position.y); break;   // Начало: справа от текущей позиции
        case MoveDirection::RIGHT: startPos = ivec2(position.x - 1, position.y); break;   // Начало: слева от текущей позиции
        case MoveDirection::UP:    startPos = ivec2(position.x, position.y + 1); break;   // Начало: снизу от текущей позиции
        case MoveDirection::DOWN:  startPos = ivec2(position.x, position.y - 1); break;   // Начало: сверху от текущей позиции
        default: startPos = position; break;  // По умолчанию: текущая позиция
        }

        // Вычисляем мировые координаты начальной позиции
        vec3 startWorldPos = vec3((startPos.x - 10) * 1.0f, 0.5f, (startPos.y - 10) * 1.0f);
        // Вычисляем мировые координаты целевой позиции
        vec3 targetWorldPos = vec3((position.x - 10) * 1.0f, 0.5f, (position.y - 10) * 1.0f);

        // Линейно интерполируем позицию между начальной и целевой на основе прогресса
        vec3 currentWorldPos = startWorldPos + (targetWorldPos - startWorldPos) * progress;
        graphicObject.setPosition(currentWorldPos);  // Устанавливаем текущую промежуточную позицию
    }
}

// Метод для отрисовки объекта на экране
void GameObject::draw()
{
    graphicObject.draw();  // Делегируем отрисовку связанному графическому объекту
}