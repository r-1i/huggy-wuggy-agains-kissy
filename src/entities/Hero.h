#pragma once

#include <entities/HeroTemplate.h>
#include <items/Item.h>

#include <memory>
#include <string>

class Hero {
 private:
  std::unique_ptr<Item> equipedArmor;
  std::unique_ptr<Item> equipedWeapon;

 public:
  Hero(const HeroTemplate& heroTemplate);
  std::string name;
  int price;
  int maxHealth;
  int currentHealth;
  int damage;
  int armor = 0;
  std::string iconPath;
  std::string spritePath;

  void equipWeapon(std::unique_ptr<Item>);
  void equipArmor(std::unique_ptr<Item>);
  std::unique_ptr<Item> unequipWeapon();
  std::unique_ptr<Item> unequipArmor();
  const Item* getWeapon() const;
  const Item* getArmor() const;
  Item* getWeapon();
  Item* getArmor();
};
