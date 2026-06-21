#include "td/app/AudioManager.hpp"
#include <raylib.h>

namespace td {

AudioManager::AudioManager(ResourceManager& res, float volume, bool muted)
    : res_(res), volume_(volume), muted_(muted) {
    // Preload all sound assets up front so first-play latency is avoided.
    // tryLoadSound silently skips missing files, keeping audio non-critical.
    for (const auto& p : {"assets/sounds/shoot.wav", "assets/sounds/hit.wav",
                           "assets/sounds/death.wav", "assets/sounds/wave.wav",
                           "assets/sounds/gameover.wav", "assets/sounds/win.wav",
                           "assets/sounds/ui.wav"})
        res_.tryLoadSound(p);
}

void AudioManager::tryPlay(const std::string& path) {
    if (muted_) return;
    try {
        Sound& s = res_.sound(path);
        SetSoundVolume(s, volume_);
        PlaySound(s);
    } catch (...) {}
}

void AudioManager::playShoot()      { tryPlay("assets/sounds/shoot.wav"); }
void AudioManager::playHit()        { tryPlay("assets/sounds/hit.wav"); }
void AudioManager::playEnemyDeath() { tryPlay("assets/sounds/death.wav"); }
void AudioManager::playWaveStart()  { tryPlay("assets/sounds/wave.wav"); }
void AudioManager::playGameOver()   { tryPlay("assets/sounds/gameover.wav"); }
void AudioManager::playWin()        { tryPlay("assets/sounds/win.wav"); }
void AudioManager::playUI()         { tryPlay("assets/sounds/ui.wav"); }

void AudioManager::setVolume(float v) { volume_ = v; }
void AudioManager::setMuted(bool m)   { muted_ = m; }

void AudioManager::applySettings(const Settings& s) {
    setVolume(s.masterVolume);
    setMuted(s.muted);
}

} // namespace td
