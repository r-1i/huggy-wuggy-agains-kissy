#include "AudioManager.h"

#include <algorithm>
#include <filesystem>

AudioManager& AudioManager::instance() {
  static AudioManager inst;
  return inst;
}

sf::SoundBuffer& AudioManager::getBuffer(const std::string& name) {
  auto it = buffers_.find(name);
  if (it != buffers_.end()) return it->second;

  sf::SoundBuffer buffer;
  std::string path = "assets/sounds/" + name + ".wav";
  if (std::filesystem::exists(path)) buffer.loadFromFile(path);
  auto [inserted, _] = buffers_.emplace(name, std::move(buffer));
  return inserted->second;
}

void AudioManager::playSound(const std::string& name) {
  activeSounds_.erase(std::remove_if(activeSounds_.begin(), activeSounds_.end(),
                                     [](const sf::Sound& sound) {
                                       return sound.getStatus() ==
                                              sf::Sound::Status::Stopped;
                                     }),
                      activeSounds_.end());

  activeSounds_.emplace_back(getBuffer(name));
  activeSounds_.back().play();
}

void AudioManager::playMusic(const std::string& path, bool loop, float volume) {
  if (currentMusicPath_ == path &&
      music_.getStatus() != sf::Music::Status::Stopped) {
    music_.setVolume(volume);
    return;
  }

  if (std::filesystem::exists(path) && music_.openFromFile(path)) {
    currentMusicPath_ = path;
    musicLooping_ = loop;
    music_.setLooping(loop);
    music_.setVolume(volume);
    music_.play();
  }
}

void AudioManager::stopMusic() {
  music_.stop();
  currentMusicPath_.clear();
}

void AudioManager::update() {
  if (currentMusicPath_.empty() || !musicLooping_) return;

  if (music_.getStatus() == sf::Music::Status::Stopped) music_.play();
}
