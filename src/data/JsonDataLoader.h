#pragma once
#include <string>

#include "IDataLoader.h"

class JsonDataLoader : public IDataLoader {
 public:
  explicit JsonDataLoader(std::string dataFolderPath);

  std::vector<HeroTemplate> loadHeroes(int tavernLevel) override;
  std::vector<ItemTemplate> loadItems() override;
  std::vector<BattleConfigEntry> loadBattleConfig() override;
  EnemyTemplate loadEnemyTemplate(const std::string& path) override;

 private:
  std::string dataFolderPath_;
};
