#include "RoomState.h"

#include "../core/AudioManager.h"
#include "../core/GameStateManager.h"
#include "../core/GameWorld.h"

RoomState::RoomState(GameStateManager& gsm, GameWorld& gameWorld,
                     const BattleConfigEntry& config, int roomIndex, RoomKind kind,
                     bool& isManualMode, float& speedMultiplier, FinishCallback onFinished)
    : gsm_(gsm),
      isManualMode_(isManualMode),
      speedMultiplier_(speedMultiplier),
      onFinished_(std::move(onFinished)),
      battleRoom_(config, kind, gameWorld.getCurrentParty(), gameWorld.getAssetManager()),
      btnAutoManual_(L"", {1280.f - 210.f, 10.f}, {200.f, 60.f}),
      btnSpeed1_(L"x1", {1280.f - 210.f - 10.f - 60.f, 10.f}, {60.f, 60.f}),
      btnSpeed2_(L"x2", {1280.f - 210.f - 20.f - 120.f, 10.f}, {60.f, 60.f}),
      btnSpeed4_(L"x4", {1280.f - 210.f - 30.f - 180.f, 10.f}, {60.f, 60.f}),
      btnSpeed16_(L"x16", {1280.f - 210.f - 40.f - 240.f, 10.f}, {60.f, 60.f}),
      font_("assets/fonts/DelaGothicOne-Regular.ttf"),
      roomLabel_(font_, "Room " + std::to_string(roomIndex) + "/100", 24U) {
  battleRoom_.setManualMode(isManualMode_);
  refreshButtonLabel();

  btnSpeed1_.onClick = [this]() { speedMultiplier_ = 1.f; };
  btnSpeed2_.onClick = [this]() { speedMultiplier_ = 2.f; };
  btnSpeed4_.onClick = [this]() { speedMultiplier_ = 4.f; };
  btnSpeed16_.onClick = [this]() { speedMultiplier_ = 16.f; };

  if (!config.soundtrackPath.empty())
    AudioManager::instance().playMusic(config.soundtrackPath);

  roomLabel_.setFillColor(sf::Color::White);
  roomLabel_.setPosition({10.f, 10.f});
}

void RoomState::refreshButtonLabel() {
  btnAutoManual_ = Button(isManualMode_ ? L"Manual" : L"Auto",
                          {1280.f - 210.f, 10.f}, {200.f, 60.f});
  btnAutoManual_.onClick = [this]() {
    isManualMode_ = !isManualMode_;
    battleRoom_.setManualMode(isManualMode_);
    refreshButtonLabel();
  };
}

void RoomState::handleInput(const sf::Event& event) {
  btnAutoManual_.handleInput(event);
  btnSpeed1_.handleInput(event);
  btnSpeed2_.handleInput(event);
  btnSpeed4_.handleInput(event);
  btnSpeed16_.handleInput(event);

  if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
    if (click->button == sf::Mouse::Button::Left)
      battleRoom_.handleClick(sf::Vector2f(click->position));
  }
}

void RoomState::update(float dt) {
  if (finished_) return;

  battleRoom_.update(dt * speedMultiplier_);

  if (battleRoom_.isFinished()) {
    finished_ = true;
    if (battleRoom_.isCleared())
      AudioManager::instance().playSound("room_completed");
    onFinished_(battleRoom_.getCoinsEarned(), battleRoom_.takeLootEarned(),
                battleRoom_.isPlayerWiped());
    gsm_.popState();
  }
}

void RoomState::onResume() {}

void RoomState::render(sf::RenderWindow& window) {
  battleRoom_.render(window);
  btnAutoManual_.render(window);
  btnSpeed1_.render(window);
  btnSpeed2_.render(window);
  btnSpeed4_.render(window);
  btnSpeed16_.render(window);
  window.draw(roomLabel_);
}

const bool RoomState::shouldRenderBelow() const { return false; }

const bool RoomState::shouldUpdateBelow() const { return false; }
