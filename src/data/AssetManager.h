#pragma once
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "../combat/BattleConfig.h"
#include "../entities/EnemyTemplate.h"
#include "../entities/HeroTemplate.h"
#include "../items/ItemTemplate.h"
#include "../items/LootTable.h"
#include "IDataLoader.h"

class AssetManager {
 public:
  explicit AssetManager(std::unique_ptr<IDataLoader> loader)
      : loader_(std::move(loader)) {}

  void loadAllData() {
    heroes_ = loader_->loadHeroes(1);
    items_ = loader_->loadItems();
    battleConfig_ = loader_->loadBattleConfig();
  }

  std::vector<HeroTemplate> getAvailableHeroes(int tavernLevel) {
    return loader_->loadHeroes(tavernLevel);
  }

  std::vector<ItemTemplate> getAllItems() { return loader_->loadItems(); }

  ItemTemplate getItemTemplate(const std::string& id) {
    for (const auto& item : items_) {
      if (item.id == id) return item;
    }
    throw std::runtime_error("Item template not found: " + id);
  }

  const BattleConfigEntry& getBattleConfigForRoom(int roomIndex) {
    int blockIndex = ((roomIndex - 1) / 20) + 1;
    if (blockIndex < 0 || blockIndex >= static_cast<int>(battleConfig_.size()))
      throw std::out_of_range("No battle config for room: " +
                              std::to_string(roomIndex));
    return battleConfig_[blockIndex];
  }

  const EnemyTemplate& getEnemyTemplate(const std::string& path) {
    auto it = enemyTemplateCache_.find(path);
    if (it != enemyTemplateCache_.end()) return it->second;

    auto [inserted, _] =
        enemyTemplateCache_.emplace(path, loader_->loadEnemyTemplate(path));
    return inserted->second;
  }

 private:
  std::unique_ptr<IDataLoader> loader_;
  std::vector<HeroTemplate> heroes_;
  std::vector<ItemTemplate> items_;
  std::vector<BattleConfigEntry> battleConfig_;
  std::map<std::string, EnemyTemplate> enemyTemplateCache_;
};
