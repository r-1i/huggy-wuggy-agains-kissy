#include "JsonDataLoader.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------

static json loadFile(const std::string& path) {
  std::ifstream file(path);
  if (!file.is_open())
    throw std::runtime_error("Cannot open data file: " + path);
  return json::parse(file);
}

static LootTable parseLootTable(const json& obj) {
  LootTable table;
  table.itemCountMin = obj.value("itemCountMin", 0);
  table.itemCountMax = obj.value("itemCountMax", 0);
  table.coinsMin = obj.value("coinsMin", 0);
  table.coinsMax = obj.value("coinsMax", 0);

  if (obj.contains("items")) {
    for (const auto& e : obj.at("items")) {
      LootEntry entry;
      entry.itemId = e.at("itemId").get<std::string>();
      entry.weight = e.value("weight", 1);
      entry.minQuantity = e.value("minQuantity", 1);
      entry.maxQuantity = e.value("maxQuantity", 1);
      table.items.push_back(std::move(entry));
    }
  }

  return table;
}

// ---------------------------------------------------------------------------
// public
// ---------------------------------------------------------------------------

JsonDataLoader::JsonDataLoader(std::string dataFolderPath)
    : dataFolderPath_(std::move(dataFolderPath)) {}

std::vector<HeroTemplate> JsonDataLoader::loadHeroes(int tavernLevel) {
  auto j = loadFile(dataFolderPath_ + "/heroes.json");

  std::vector<HeroTemplate> result;
  for (const auto& item : j) {
    if (item.value("minTavernLevel", 1) > tavernLevel) continue;

    HeroTemplate h;
    h.name = item.at("name").get<std::string>();
    h.maxHp = item.at("maxHp").get<int>();
    h.damage = item.at("damage").get<int>();
    h.price = item.at("price").get<int>();
    h.minTavernLevel = item.value("minTavernLevel", 1);
    h.spritePath = item.value("spritePath", "");
    h.iconPath = item.value("iconPath", h.spritePath);
    result.push_back(std::move(h));
  }
  return result;
}

std::vector<ItemTemplate> JsonDataLoader::loadItems() {
  auto j = loadFile(dataFolderPath_ + "/items.json");

  std::vector<ItemTemplate> result;
  for (const auto& item : j) {
    ItemTemplate t;
    t.id = item.at("id").get<std::string>();
    t.name = item.at("name").get<std::string>();
    t.type = item.value("type", "weapon");
    t.effectValue = item.value("effectValue", 0);
    t.price = item.value("price", 0);
    t.spritePath = item.value("spritePath", "");
    result.push_back(std::move(t));
  }
  return result;
}

std::vector<BattleConfigEntry> JsonDataLoader::loadBattleConfig() {
  auto j = loadFile(dataFolderPath_ + "/battle_config.json");

  std::vector<BattleConfigEntry> result;
  for (const auto& item : j) {
    BattleConfigEntry entry;
    entry.backgroundPath = item.value("backgroundPath", "");
    entry.minEnemies = item.value("minEnemies", 1);
    entry.maxEnemies = item.value("maxEnemies", 1);
    entry.chestPath = item.value("chestPath", "");
    entry.bossPath = item.value("bossPath", "");
    entry.soundtrackPath = item.value("soundtrackPath", "");

    if (item.contains("enemyGroups")) {
      for (const auto& g : item.at("enemyGroups")) {
        EnemyGroupConfig group;
        group.path = g.at("path").get<std::string>();
        group.weight = g.value("weight", 1);
        entry.enemyGroups.push_back(std::move(group));
      }
    }

    result.push_back(std::move(entry));
  }
  return result;
}

EnemyTemplate JsonDataLoader::loadEnemyTemplate(const std::string& path) {
  auto j = loadFile(path);

  EnemyTemplate e;
  e.name = j.at("name").get<std::string>();
  e.hp = j.at("hp").get<int>();
  e.damage = j.at("damage").get<int>();
  e.spritePath = j.value("spritePath", "");

  if (j.contains("lootTable"))
    e.lootTable = parseLootTable(j.at("lootTable"));

  return e;
}
