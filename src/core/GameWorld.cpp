#include "GameWorld.h"

#include "data/JsonDataLoader.h"

GameWorld::GameWorld()
    : assetMgr_(std::make_unique<JsonDataLoader>("assets/data")),
      coins_(0),
      tavernLevel_(1) {
  assetMgr_.loadAllData();
}

GameWorld::GameWorld(std::unique_ptr<IDataLoader> loader)
    : assetMgr_(std::move(loader)), coins_(0), tavernLevel_(1) {
  assetMgr_.loadAllData();
}

AssetManager& GameWorld::getAssetManager() { return assetMgr_; }

int GameWorld::getCoins() { return coins_; }

std::vector<Hero>& GameWorld::getCurrentParty() { return currentParty_; }

void GameWorld::addCoins(int amount) { coins_ += amount; }

bool GameWorld::tryConsumeCoins(int amount) {
  if (coins_ >= amount) {
    coins_ -= amount;
    return true;
  }
  return false;
}

void GameWorld::addItem(std::unique_ptr<Item> item) {
  if (item) inventory_.push_back(std::move(item));
}

std::vector<std::unique_ptr<Item>>& GameWorld::getInventory() {
  return inventory_;
}

bool GameWorld::tryRecruitHero(const HeroTemplate& heroTemplate) {
  if (currentParty_.size() < kMaxSquadSize) {
    currentParty_.push_back(Hero(heroTemplate));
    return true;
  }
  return false;
}

bool GameWorld::sellHero(int index) {
  if (index < 0 || index >= static_cast<int>(currentParty_.size()))
    return false;
  addCoins(currentParty_[index].price / 2);
  if (auto w = currentParty_[index].unequipWeapon())
    inventory_.push_back(std::move(w));
  if (auto a = currentParty_[index].unequipArmor())
    inventory_.push_back(std::move(a));
  currentParty_.erase(currentParty_.begin() + index);
  return true;
}

void GameWorld::clearParty() { currentParty_.clear(); }

int GameWorld::getTavernLevel() { return tavernLevel_; }

bool GameWorld::tryUpgradeTavern() {
  if (tavernLevel_ >= kMaxTavernLevel) return false;
  if (!tryConsumeCoins(kTavernUpgradeCost)) return false;
  ++tavernLevel_;
  return true;
}

std::vector<HeroTemplate> GameWorld::getAvailibleHeroesForTavern() {
  return assetMgr_.getAvailableHeroes(tavernLevel_);
}

void GameWorld::startNewRun() {
  for (auto& hero : currentParty_) hero.currentHealth = hero.maxHealth;
}

void GameWorld::finishRun(int goldFromRun,
                          std::vector<std::unique_ptr<Item>> loot) {
  addCoins(goldFromRun);

  for (auto& item : loot) addItem(std::move(item));
}
