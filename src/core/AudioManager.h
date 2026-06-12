#pragma once

#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <vector>

class AudioManager {
 public:
  static AudioManager& instance();

  void playSound(const std::string& name);
  void playMusic(const std::string& path, bool loop = true, float volume = 100.f);
  void stopMusic();
  void update();

  AudioManager(const AudioManager&) = delete;
  AudioManager& operator=(const AudioManager&) = delete;

 private:
  AudioManager() = default;
  sf::SoundBuffer& getBuffer(const std::string& name);

  std::map<std::string, sf::SoundBuffer> buffers_;
  std::vector<sf::Sound> activeSounds_;
  sf::Music music_;
  std::string currentMusicPath_;
  bool musicLooping_ = true;
};
