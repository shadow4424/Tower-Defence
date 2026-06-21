#pragma once
#include "td/app/ResourceManager.hpp"
#include "td/core/SaveSystem.hpp"
#include <string>

namespace td {

/// Thin wrapper around ResourceManager that maps game events to sound effects.
/// Volume and mute state are managed here so callers never touch raylib directly.
/// Missing sound files are silently ignored — the game runs fine without audio assets.
class AudioManager {
public:
    explicit AudioManager(ResourceManager& res, float volume = 1.f, bool muted = false);

    void playShoot();
    void playHit();
    void playEnemyDeath();
    void playWaveStart();
    void playGameOver();
    void playWin();
    void playUI();

    void  setVolume(float v);
    void  setMuted(bool m);
    float volume() const { return volume_; }
    bool  muted()  const { return muted_; }

    /// Applies volume and mute state from a saved Settings object.
    void applySettings(const Settings& s);

private:
    ResourceManager& res_;
    float volume_{1.f};
    bool  muted_{false};

    /// Plays a sound by asset path; silently skips if muted or file unavailable.
    void tryPlay(const std::string& path);
};

} // namespace td
