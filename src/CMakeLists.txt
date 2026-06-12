find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(huggy-pop-it-battle
    "huggy-pop-it-battle.cpp"
    "core/Game.cpp"
    "core/GameStateManager.cpp"
    "core/GameWorld.cpp"
    "core/AudioManager.cpp"
    "states/TavernState.cpp"
    "ui/Button.cpp"
    "data/JsonDataLoader.cpp"
    "ui/HeroRecruitCard.cpp"
    "states/RecruitModalState.cpp"
    "states/PartyManagementState.cpp"
    "ui/HeroManageCard.cpp"
    "items/Item.cpp"
    "items/AttackBonusEffect.cpp"
    "items/DefenceBonusEffect.cpp"
    "items/LootTable.cpp"
    "items/ItemFactory.cpp"

    "combat/CombatEntity.cpp"
    "combat/AutoTargetSelector.cpp"
    "combat/ManualTargetSelector.cpp"
    "combat/BattleRoom.cpp"

    "states/BattleState.cpp"
    "states/RoomState.cpp"
    "states/BattleResultState.cpp"

    "states/IGameState.h"
    "entities/Hero.h"
    "entities/HeroTemplate.h"
    "entities/EnemyTemplate.h"
    "items/Item.h"
    "items/ItemEffect.h"
    "items/AttackBonusEffect.h"
    "items/DefenceBonusEffect.h"
    "items/LootEntry.h"
    "items/LootTable.h"
    "items/ItemTemplate.h"
    "items/ItemFactory.h"
    "data/AssetManager.h"
    "data/IDataLoader.h"

    "combat/BattleConfig.h"
    "combat/ITargetSelector.h"
    "combat/AutoTargetSelector.h"
    "combat/ManualTargetSelector.h"
    "combat/CombatEntity.h"
    "combat/BattleRoom.h"

    "states/BattleState.h"
    "states/RoomState.h"
    "states/BattleResultState.h"

    "states/TavernState.h"
    "ui/HeroRecruitCard.h"
    "ui/Button.h"
 "states/PartyManagementState.h" "states/RecruitModalState.h" "entities/Hero.cpp"
 "ui/HeroManageCard.h"
 "ui/EquipSlot.cpp"
 "ui/EquipSlot.h"
 "states/ItemSelectState.cpp"
 "states/ItemSelectState.h"
 "core/AudioManager.h")

target_link_libraries(huggy-pop-it-battle PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio nlohmann_json::nlohmann_json)

set_target_properties(huggy-pop-it-battle PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_include_directories(huggy-pop-it-battle PRIVATE ${CMAKE_SOURCE_DIR}/src)

add_custom_command(TARGET huggy-pop-it-battle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "C:/_Learning/CPP/SFML/SFML-3.0.2/bin"
    $<TARGET_FILE_DIR:huggy-pop-it-battle>
)

add_custom_command(TARGET huggy-pop-it-battle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/src/assets"
    "$<TARGET_FILE_DIR:huggy-pop-it-battle>/assets"
)