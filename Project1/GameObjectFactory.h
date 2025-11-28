#pragma once
#include "includer.h"
#include <map>
#include "Mesh.h"
#include "Material.h"  // Изменено на базовый класс
#include "GameObject.h"

enum class GameObjectType {
    LIGHT_OBJECT,
    HEAVY_OBJECT,
    BORDER_OBJECT,
    PLAYER,
    BOMB,
    MONSTER
};

class GameObjectFactory
{
public:
    GameObjectFactory();
    bool init(std::string filename);
    std::shared_ptr<GameObject> create(GameObjectType type, int x, int y);

private:
    std::vector<std::shared_ptr<Mesh>> meshes;
    std::vector<std::shared_ptr<Material>> materials;  // Изменено на базовый класс
};