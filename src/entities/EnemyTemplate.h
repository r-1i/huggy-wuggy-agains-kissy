#pragma once
#include <string>
#include "../items/LootTable.h"

struct EnemyTemplate {
    std::string name;
    int hp = 0;
    int damage = 0;
    std::string spritePath;
    LootTable lootTable;
};
