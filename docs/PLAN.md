# План работы (3 дня)

## День 1 — Инвентарь/предметы + панель отряда (пункт 1)

- [x] Реализовать `Item`/`ItemEffect`/`AttackBonusEffect`/`DefenceBonusEffect` по `docs/ClassDiagram.md` — сейчас `Item` пустой, а `Hero::equipWeapon`/`equipArmor` принимают `unique_ptr<Item>`, который ничего не делает.
- [x] Доделать заглушки `GameWorld`: `addCoins(int)`, `addItem`, `clearParty`, `finishRun`, `startNewRun` (нужны для пунктов 4–6 позже).
- [x] В `TavernState` заполнить слоты `squadUISprite_` иконками героев из `gameWorld_.getCurrentParty()`. Решено: добавлено поле `iconPath` в `HeroTemplate`/`Hero`, заполняется в `heroes.json` (с фолбэком на `spritePath`), иконки лежат в `assets/sprites/icons/`.
- [x] Обновить отображение при найме/после покупки — `refreshPartySlots()` вызывается в конструкторе и в `onResume()`, который срабатывает при возврате из `RecruitModalState`.

## День 2 — Управление отрядом + вход в бой (пункты 2, 3, частично 7)

- [ ] Реализовать `PartyManagementState` с нуля (сейчас это пустой класс без `.cpp`): список героев (`HeroEquipRow`), слоты экипировки (`EquipSlot`), кнопка продажи героя за `price / 2`, добавление/снятие предметов атаки/защиты.
- [ ] Подключить уже существующую `btnPartyManagement_` в `TavernState` к открытию этого state (сейчас не привязана).
- [ ] Реализовать кнопку "To Battle!" (`btnGoToBattle_` уже создана, но без `onClick`) — пуш нового `BattleState` поверх `TavernState`.
- [ ] Параллельно — добить данные для пункта 7: дополнить `enemies.json`/`rooms.json` новыми типами мобов и комнатами (это чисто данные, не зависит от боевого кода, можно делать в простое между задачами).

## День 3 — Боевая система (пункты 4, 5, 6) — самый объёмный блок

- [ ] Реализовать `CombatEntity`, `ITargetSelector`, `ManualTargetSelector`, `AutoTargetSelector` по `docs/BattleState_Class.md`.
- [ ] Реализовать `BattleRoom` и `BattleState` по циклу из `docs/BattleState_Sequence.md` и `docs/RunLifecycle_Activity.md`: фаза игроков → фаза врагов, проверка `isCleared()`/`isPlayerWiped()`.
- [ ] Ручной выбор цели: индикатор над выбранным врагом + кнопка атаки на интерфейсе (управляется через `ManualTargetSelector` + `isManualMode`).
- [ ] Поражение: `finishRun(defeat)` с передачей заработанного золота/лута, возврат в `TavernState`.
- [ ] Победа: проверка `roomIndex > 100` (`TOTAL_ROOMS`), `finishRun(victory)`.
