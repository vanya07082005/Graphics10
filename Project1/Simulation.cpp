#include "Simulation.h"
#include "Data.h"
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace glm;

// Константы для управления камерой и игроком
static const float ROTATION_SPEED_DEG_PER_SEC = 90.0f;
static const float ZOOM_SPEED_UNITS_PER_SEC = 20.0f;
static const float PLAYER_MOVE_SPEED = 3.0f;
static const float MONSTER_MOVE_SPEED = 0.7f; // Монстры медленнее игрока

// ========== ФУНКЦИИ ДЛЯ МОНСТРОВ ==========
bool isBombAt(int x, int y) {
    if (bomb == nullptr) return false;
    ivec2 bombPos = bomb->getPosition();
    return (bombPos.x == x && bombPos.y == y);
}
// Инициализация генератора случайных чисел
void initRandom() {
    static bool initialized = false;
    if (!initialized) {
        srand(static_cast<unsigned int>(time(nullptr)));
        initialized = true;
    }
}

// Проверка, свободна ли ячейка для монстра
bool isCellFreeForMonster(int x, int y) {
    if (x < 0 || x >= 21 || y < 0 || y >= 21) return false;

    // Проверяем карту проходимости - бомба блокирует (тип 3)
    if (passabilityMap[y][x] != 0) return false;

    // Проверяем, нет ли объекта в этой ячейке
    if (mapObjects[y][x] != nullptr) {
        // Если в ячейке игрок - монстр может туда переместиться (столкновение)
        if (player != nullptr) {
            ivec2 playerPos = player->getPosition();
            if (playerPos.x == x && playerPos.y == y) {
                return true;
            }
        }

        // ДОБАВЛЯЕМ: если в ячейке бомба - НЕ разрешаем движение
        if (bomb != nullptr) {
            ivec2 bombPos = bomb->getPosition();
            if (bombPos.x == x && bombPos.y == y) {
                return false; // Бомба блокирует движение монстров
            }
        }

        return false; // В ячейке другой объект
    }

    return true;
}

// Глобальная переменная для памяти направлений монстров
static std::map<std::shared_ptr<GameObject>, MoveDirection> monsterLastDirection;

// Выбор следующего направления для монстра - СЛУЧАЙНЫЙ но без зацикливания
MoveDirection chooseMonsterDirection(int mx, int my, std::shared_ptr<GameObject> monster) {
    initRandom();

    vector<MoveDirection> possibleDirections;

    // Сначала проверяем все возможные направления
    /*if (isCellFreeForMonster(mx - 1, my)) possibleDirections.push_back(MoveDirection::LEFT);
    if (isCellFreeForMonster(mx + 1, my)) possibleDirections.push_back(MoveDirection::RIGHT);
    if (isCellFreeForMonster(mx, my - 1)) possibleDirections.push_back(MoveDirection::UP);
    if (isCellFreeForMonster(mx, my + 1)) possibleDirections.push_back(MoveDirection::DOWN);*/

    if (isCellFreeForMonster(mx - 1, my) && !isBombAt(mx - 1, my))
        possibleDirections.push_back(MoveDirection::LEFT);
    if (isCellFreeForMonster(mx + 1, my) && !isBombAt(mx + 1, my))
        possibleDirections.push_back(MoveDirection::RIGHT);
    if (isCellFreeForMonster(mx, my - 1) && !isBombAt(mx, my - 1))
        possibleDirections.push_back(MoveDirection::UP);
    if (isCellFreeForMonster(mx, my + 1) && !isBombAt(mx, my + 1))
        possibleDirections.push_back(MoveDirection::DOWN);

    if (possibleDirections.empty()) {
        monsterLastDirection[monster] = MoveDirection::STOP;
        return MoveDirection::STOP; // Некуда двигаться
    }

    // Получаем последнее направление этого монстра
    MoveDirection lastDir = monsterLastDirection[monster];

    // Если есть только одно направление - используем его
    if (possibleDirections.size() == 1) {
        monsterLastDirection[monster] = possibleDirections[0];
        return possibleDirections[0];
    }

    // Исключаем противоположное направление, чтобы избежать "вперед-назад"
    vector<MoveDirection> filteredDirections;
    for (MoveDirection dir : possibleDirections) {
        bool isOpposite = false;

        if (lastDir == MoveDirection::LEFT && dir == MoveDirection::RIGHT) isOpposite = true;
        if (lastDir == MoveDirection::RIGHT && dir == MoveDirection::LEFT) isOpposite = true;
        if (lastDir == MoveDirection::UP && dir == MoveDirection::DOWN) isOpposite = true;
        if (lastDir == MoveDirection::DOWN && dir == MoveDirection::UP) isOpposite = true;

        if (!isOpposite) {
            filteredDirections.push_back(dir);
        }
    }

    // Если после фильтрации остались направления - используем их
    if (!filteredDirections.empty()) {
        int randomIndex = rand() % filteredDirections.size();
        monsterLastDirection[monster] = filteredDirections[randomIndex];
        return filteredDirections[randomIndex];
    }

    // Если все направления противоположные - используем все возможные
    int randomIndex = rand() % possibleDirections.size();
    monsterLastDirection[monster] = possibleDirections[randomIndex];
    return possibleDirections[randomIndex];
}

// Обновляем вызов в moveMonster
void moveMonster(std::shared_ptr<GameObject> monster) {
    if (monster == nullptr || monster->isMoving()) return;

    ivec2 monsterPos = monster->getPosition();
    int mx = monsterPos.x;
    int my = monsterPos.y;

    // Выбираем направление (теперь передаем monster)
    MoveDirection direction = chooseMonsterDirection(mx, my, monster);
    if (direction == MoveDirection::STOP) return;

    // Остальной код без изменений...
    int targetX = mx, targetY = my;

    switch (direction) {
    case MoveDirection::LEFT: targetX--; break;
    case MoveDirection::RIGHT: targetX++; break;
    case MoveDirection::UP: targetY--; break;
    case MoveDirection::DOWN: targetY++; break;
    default: return;
    }

    // ДОБАВЬ ЭТУ ПРОВЕРКУ - если на целевой клетке бомба, не двигаемся
    if (isBombAt(targetX, targetY)) {
        return;
    }
    // ПРОВЕРЯЕМ СТОЛКНОВЕНИЕ С ИГРОКОМ
    if (player != nullptr) {
        ivec2 playerPos = player->getPosition();
        if (playerPos.x == targetX && playerPos.y == targetY) {
            // Игрок погибает
            cout << "Player died! Game over." << endl;

            // Освобождаем позицию игрока на карте
            mapObjects[playerPos.y][playerPos.x] = nullptr;
            passabilityMap[playerPos.y][playerPos.x] = 0;

            player = nullptr;
            return; // Прерываем движение монстра
        }
    }

    // Если игрок жив или столкновения нет - двигаем монстра
    mapObjects[my][mx] = nullptr;
    passabilityMap[my][mx] = 0;
    mapObjects[targetY][targetX] = monster;
    passabilityMap[targetY][targetX] = 0;

    // Запускаем ПЛАВНОЕ движение монстра
    monster->move(direction, MONSTER_MOVE_SPEED);
}

// Симуляция всех монстров
void monstersSimulation(float simulationTime) {
    // Сначала симулируем всех монстров (ПЛАВНОЕ движение)
    for (auto& monster : monsters) {
        if (monster != nullptr) {
            monster->simulate(simulationTime); // Это обеспечивает плавность!

            // СРАЗУ ЖЕ начинаем следующее движение, если монстр остановился
            if (!monster->isMoving()) {
                moveMonster(monster);
            }
        }
    }
}

// ========== ОСНОВНЫЕ ФУНКЦИИ СИМУЛЯЦИИ ==========

float getSimulationTime()
{
    static LARGE_INTEGER freq = {};
    static LARGE_INTEGER last = {};
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);

    double delta = 0.0;
    if (last.QuadPart != 0) {
        delta = double(now.QuadPart - last.QuadPart) / double(freq.QuadPart);
    }
    last = now;

    // Ограничиваем delta time чтобы избежать больших скачков
    if (delta > 0.1f) delta = 0.1f;

    return static_cast<float>(delta);
}

void cameraSimulation(float simulationTime)
{
    if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
        camera.rotateLeftRight(ROTATION_SPEED_DEG_PER_SEC * simulationTime);
    }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
        camera.rotateLeftRight(-ROTATION_SPEED_DEG_PER_SEC * simulationTime);
    }
    if (GetAsyncKeyState(VK_UP) & 0x8000) {
        camera.rotateUpDown(ROTATION_SPEED_DEG_PER_SEC * simulationTime);
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
        camera.rotateUpDown(-ROTATION_SPEED_DEG_PER_SEC * simulationTime);
    }
    if ((GetAsyncKeyState(VK_ADD) & 0x8000) || (GetAsyncKeyState(VK_OEM_PLUS) & 0x8000)) {
        camera.zoomInOut(ZOOM_SPEED_UNITS_PER_SEC * simulationTime);
    }
    if ((GetAsyncKeyState(VK_SUBTRACT) & 0x8000) || (GetAsyncKeyState(VK_OEM_MINUS) & 0x8000)) {
        camera.zoomInOut(-ZOOM_SPEED_UNITS_PER_SEC * simulationTime);
    }
}

void gameObjectsSimulation(float simulationTime)
{
    for (int y = 0; y < 21; ++y) {
        for (int x = 0; x < 21; ++x) {
            if (mapObjects[y][x] != nullptr) {
                mapObjects[y][x]->simulate(simulationTime);
            }
        }
    }
}

void movePlayer()
{
    if (player == nullptr || player->isMoving()) return;

    ivec2 playerPos = player->getPosition();
    int px = playerPos.x;
    int py = playerPos.y;

    // Движение влево (A)
    if (GetAsyncKeyState('A') & 0x8000) {
        int targetX = px - 1;
        int targetY = py;

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            // ИЗМЕНЕНИЕ: проверяем что ячейка свободна (0) и нет объекта
            if (cellType == 0 && targetObject == nullptr && !isBombAt(targetX, targetY)) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetX = targetX - 1;
                if (objectTargetX >= 0 && objectTargetX < 21) {
                    int behindCellType = passabilityMap[targetY][objectTargetX];
                    auto behindObject = mapObjects[targetY][objectTargetX];

                    // ДОБАВЛЯЕМ: проверяем что за объектом нет бомбы
                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[targetY][objectTargetX] = targetObject;
                        passabilityMap[targetY][objectTargetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Движение вправо (D)
    else if (GetAsyncKeyState('D') & 0x8000) {
        int targetX = px + 1;
        int targetY = py;

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            // ИЗМЕНЕНИЕ: проверяем что ячейка свободна (0) и нет объекта
            if (cellType == 0 && targetObject == nullptr && !isBombAt(targetX, targetY)) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetX = targetX + 1;
                if (objectTargetX >= 0 && objectTargetX < 21) {
                    int behindCellType = passabilityMap[targetY][objectTargetX];
                    auto behindObject = mapObjects[targetY][objectTargetX];

                    // ДОБАВЛЯЕМ: проверяем что за объектом нет бомбы
                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[targetY][objectTargetX] = targetObject;
                        passabilityMap[targetY][objectTargetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Движение вверх (W)
    else if (GetAsyncKeyState('W') & 0x8000) {
        int targetX = px;
        int targetY = py - 1;

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            // ИЗМЕНЕНИЕ: проверяем что ячейка свободна (0) и нет объекта
            if (cellType == 0 && targetObject == nullptr && !isBombAt(targetX, targetY)) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetY = targetY - 1;
                if (objectTargetY >= 0 && objectTargetY < 21) {
                    int behindCellType = passabilityMap[objectTargetY][targetX];
                    auto behindObject = mapObjects[objectTargetY][targetX];

                    // ДОБАВЛЯЕМ: проверяем что за объектом нет бомбы
                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[objectTargetY][targetX] = targetObject;
                        passabilityMap[objectTargetY][targetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Движение вниз (S)
    else if (GetAsyncKeyState('S') & 0x8000) {
        int targetX = px;
        int targetY = py + 1;

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            // ИЗМЕНЕНИЕ: проверяем что ячейка свободна (0) и нет объекта
            if (cellType == 0 && targetObject == nullptr && !isBombAt(targetX, targetY)) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetY = targetY + 1;
                if (objectTargetY >= 0 && objectTargetY < 21) {
                    int behindCellType = passabilityMap[objectTargetY][targetX];
                    auto behindObject = mapObjects[objectTargetY][targetX];

                    // ДОБАВЛЯЕМ: проверяем что за объектом нет бомбы
                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[objectTargetY][targetX] = targetObject;
                        passabilityMap[objectTargetY][targetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
}

void simulation()
{
    float simulationTime = getSimulationTime();
    if (simulationTime <= 0.0f) return;

    cameraSimulation(simulationTime);
    gameObjectsSimulation(simulationTime);
    monstersSimulation(simulationTime);
    bombSimulation(simulationTime);
    movePlayer();
    glutPostRedisplay();
}

// ========== ФУНКЦИИ ДЛЯ РАБОТЫ С БОМБОЙ ==========

// Проверка, заблокирована ли ячейка (стена или тяжелый объект)
bool isCellBlocked(int x, int y) {
    if (x < 0 || x >= 21 || y < 0 || y >= 21) return true;
    return passabilityMap[y][x] == 2 || passabilityMap[y][x] == 3;
}

// Размещение бомбы - ИСПРАВЛЕННАЯ ВЕРСИЯ
void placeBomb() {
    if (bombPlaced || player == nullptr || player->isMoving()) return;

    ivec2 playerPos = player->getPosition();
    int px = playerPos.x;
    int py = playerPos.y;

    // Проверяем, есть ли свободная ячейка рядом для бомбы
    vector<ivec2> possiblePositions;
    possiblePositions.push_back(ivec2(px , py));
     //Проверяем все 4 направления вокруг игрока
   // if (px > 0 && passabilityMap[py][px - 1] == 0 && mapObjects[py][px - 1] == nullptr)
   //     possiblePositions.push_back(ivec2(px - 1, py)); // слева
   //if (px < 20 && passabilityMap[py][px + 1] == 0 && mapObjects[py][px + 1] == nullptr)
   //     possiblePositions.push_back(ivec2(px + 1, py)); // справа
   // if (py > 0 && passabilityMap[py - 1][px] == 0 && mapObjects[py - 1][px] == nullptr)
   //     possiblePositions.push_back(ivec2(px, py - 1)); // сверху
   // if (py < 20 && passabilityMap[py + 1][px] == 0 && mapObjects[py + 1][px] == nullptr)
   //     possiblePositions.push_back(ivec2(px, py + 1)); // снизу

   // if (possiblePositions.empty()) {
   //    cout << "No space to place bomb!" << endl;
   //     return;
   // }

    // Берем первую доступную позицию
    ivec2 bombPos = possiblePositions[0];
    bomb = gameObjectFactory.create(GameObjectType::BOMB, bombPos.x, bombPos.y);

    if (bomb != nullptr) {
        bombPlaced = true;

        // Бомба занимает отдельную ячейку
        mapObjects[bombPos.y][bombPos.x] = bomb;
        passabilityMap[bombPos.y][bombPos.x] = 3; // Тип барьера

        cout << "Bomb placed at (" << bombPos.x << ", " << bombPos.y << ")" << endl;
    }
}

// Уничтожение объекта в указанном направлении от бомбы
void destroyObjectInDirection(int bombX, int bombY, int dirX, int dirY) {
    for (int distance = 1; distance <= 2; distance++) {
        int targetX = bombX + dirX * distance;
        int targetY = bombY + dirY * distance;

        if (targetX < 0 || targetX >= 21 || targetY < 0 || targetY >= 21) break;
        if (isCellBlocked(targetX, targetY)) break;

        auto targetObject = mapObjects[targetY][targetX];
        if (targetObject != nullptr) {
            // Уничтожаем легкие объекты
            if (passabilityMap[targetY][targetX] == 1) {
                mapObjects[targetY][targetX] = nullptr;
                passabilityMap[targetY][targetX] = 0;
            }
            // Уничтожаем игрока
            else if (targetObject == player) {
                mapObjects[targetY][targetX] = nullptr;
                passabilityMap[targetY][targetX] = 0;
                player = nullptr;
            }
            // Уничтожаем монстров
            else {
                for (auto it = monsters.begin(); it != monsters.end(); ++it) {
                    if (*it == targetObject) {
                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;
                        monsters.erase(it);
                        break;
                    }
                }
            }
            break; // Уничтожили первый объект - останавливаемся
        }
    }
}

// Взрыв бомбы
void explodeBomb() {
    if (!bombPlaced || bomb == nullptr) return;

    ivec2 bombPos = bomb->getPosition();
    int bombX = bombPos.x;
    int bombY = bombPos.y;

    cout << "Bomb exploded at (" << bombX << ", " << bombY << ")" << endl;

    // ОСВОБОЖДАЕМ ЯЧЕЙКУ - убираем барьер
    mapObjects[bombY][bombX] = nullptr;
    passabilityMap[bombY][bombX] = 0;

    // Уничтожаем объекты в четырех направлениях
    destroyObjectInDirection(bombX, bombY, -1, 0);
    destroyObjectInDirection(bombX, bombY, 1, 0);
    destroyObjectInDirection(bombX, bombY, 0, -1);
    destroyObjectInDirection(bombX, bombY, 0, 1);

    // Убираем бомбу
    bomb = nullptr;
    bombPlaced = false;
}

// Проверка взрыва бомбы
void checkBombExplosion() {
    if (bombPlaced) {
        static int frameCount = 0;
        frameCount++;
        
        // 180 кадров ≈ 3 секунды при 60 FPS
        if (frameCount >= 180) {
            frameCount = 0;
            explodeBomb();
        }
    } else {
        static int frameCount = 0;
        frameCount = 0;
    }
}

// Симуляция бомбы
void bombSimulation(float simulationTime) {
    // Проверяем размещение бомбы
    static bool spacePressed = false;
    bool spaceNowPressed = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

    if (spaceNowPressed && !spacePressed && !bombPlaced) {
        placeBomb();
    }
    spacePressed = spaceNowPressed;

    // Принудительный взрыв для тестирования
    if ((GetAsyncKeyState('B') & 0x8000) && bombPlaced) {
        explodeBomb();
    }

    // Проверяем взрыв бомбы
    checkBombExplosion();

    // Симулируем бомбу
    if (bomb != nullptr) {
        bomb->simulate(simulationTime);
    }
}