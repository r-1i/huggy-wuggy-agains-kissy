#include "Hero.h"

Hero::Hero(const HeroTemplate& heroTemplate)
    : name(heroTemplate.name),
      price(heroTemplate.price),
      maxHealth(heroTemplate.maxHp),
      currentHealth(heroTemplate.maxHp),
      damage(heroTemplate.damage),
      iconPath(heroTemplate.iconPath),
      spritePath(heroTemplate.spritePath) {}

void Hero::equipWeapon(std::unique_ptr<Item> item) {
  if (equipedWeapon)
    equipedWeapon->onUnequip(*this);

  equipedWeapon = std::move(item);

  if (equipedWeapon)
    equipedWeapon->onEquip(*this);
}

void Hero::equipArmor(std::unique_ptr<Item> item) {
  if (equipedArmor)
    equipedArmor->onUnequip(*this);

  equipedArmor = std::move(item);

  if (equipedArmor)
    equipedArmor->onEquip(*this);
}

std::unique_ptr<Item> Hero::unequipWeapon() {
  if (equipedWeapon) equipedWeapon->onUnequip(*this);
  return std::move(equipedWeapon);
}

std::unique_ptr<Item> Hero::unequipArmor() {
  if (equipedArmor) equipedArmor->onUnequip(*this);
  return std::move(equipedArmor);
}

const Item* Hero::getWeapon() const { return equipedWeapon.get(); }
const Item* Hero::getArmor() const { return equipedArmor.get(); }
Item* Hero::getWeapon() { return equipedWeapon.get(); }
Item* Hero::getArmor() { return equipedArmor.get(); }
