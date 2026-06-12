#pragma once

#include <string>
#include <vector>

#include "../combat/BattleConfig.h"
#include "../entities/EnemyTemplate.h"
#include "../entities/HeroTemplate.h"
#include "../items/ItemTemplate.h"
#include "../items/LootTable.h"

class IDataLoader {
 public:
  virtual std::vector<HeroTemplate> loadHeroes(int tavernLevel) = 0;
  virtual std::vector<ItemTemplate> loadItems() = 0;
  virtual std::vector<BattleConfigEntry> loadBattleConfig() = 0;
  virtual EnemyTemplate loadEnemyTemplate(const std::string& path) = 0;

  virtual ~IDataLoader() = default;
};
