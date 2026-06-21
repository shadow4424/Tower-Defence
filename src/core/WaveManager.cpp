#include "td/core/WaveManager.hpp"
#include <cmath>
#include <algorithm>

namespace td {

WaveManager::WaveManager(std::vector<WaveDef> waves, std::vector<EnemyType> enemyTypes,
                         float scalingFactor, float flatHealthMult, bool endlessMode)
    : waves_(std::move(waves)), enemyTypes_(std::move(enemyTypes)),
      scalingFactor_(scalingFactor), flatHealthMult_(flatHealthMult),
      endless_(endlessMode)
{}

void WaveManager::start() {
    if (!started_) { started_ = true; advanceToNextWave(); }
}

void WaveManager::advanceToNextWave() {
    ++waveIdx_;
    waitingForNextWave_ = false;
    spawnState_ = {};

    // In endless mode, once defined waves are exhausted, generate new ones.
    if (endless_ && waveIdx_ >= static_cast<int>(waves_.size())) {
        int genIdx = waveIdx_ - static_cast<int>(waves_.size());
        waves_.push_back(generateEndlessWave(genIdx));
    }
}

WaveDef WaveManager::generateEndlessWave(int genIdx) const {
    WaveDef w;
    w.interWaveDelay = 4.f;

    // Basic enemies — always present, scale count and speed via flatHealthMult
    {
        SpawnEntry e;
        e.enemyTypeId = "basic";
        e.count    = 6 + genIdx * 3;
        e.interval = std::max(0.25f, 1.0f - genIdx * 0.04f);
        w.entries.push_back(e);
    }
    // Fast enemies appear from gen 1 onward
    if (genIdx >= 1) {
        SpawnEntry e;
        e.enemyTypeId = "fast";
        e.count    = 4 + genIdx * 2;
        e.interval = std::max(0.2f, 0.6f - genIdx * 0.03f);
        e.startDelay = 4.f;
        w.entries.push_back(e);
    }
    // Tanks from gen 3
    if (genIdx >= 3) {
        SpawnEntry e;
        e.enemyTypeId = "tank";
        e.count    = 1 + genIdx / 2;
        e.interval = std::max(1.f, 2.5f - genIdx * 0.1f);
        e.startDelay = 7.f;
        w.entries.push_back(e);
    }
    // Boss every 5 generated waves
    if (genIdx % 5 == 4 && findEnemyType("boss")) {
        SpawnEntry e;
        e.enemyTypeId = "boss";
        e.count    = 1 + genIdx / 5;
        e.interval = 8.f;
        e.startDelay = 12.f;
        w.entries.push_back(e);
    }
    return w;
}

bool WaveManager::allWavesComplete() const {
    if (!started_) return false;
    if (endless_)  return false;   // endless never "completes"
    return waveIdx_ >= static_cast<int>(waves_.size());
}

bool WaveManager::waveInProgress() const {
    return started_ && !allWavesComplete() && !waitingForNextWave_;
}

int WaveManager::totalWaves() const {
    return endless_ ? INT_MAX : static_cast<int>(waves_.size());
}

const EnemyType* WaveManager::findEnemyType(const std::string& id) const {
    for (const auto& et : enemyTypes_)
        if (et.id == id) return &et;
    return nullptr;
}

std::vector<Enemy> WaveManager::update(float dt, const std::vector<Vec2>& waypoints) {
    std::vector<Enemy> spawned;
    if (!started_ || allWavesComplete()) return spawned;

    if (waitingForNextWave_) {
        waitTimer_ -= dt;
        if (waitTimer_ <= 0.f) advanceToNextWave();
        return spawned;
    }

    if (waveIdx_ >= static_cast<int>(waves_.size())) return spawned;

    const WaveDef& wave = waves_[waveIdx_];
    if (wave.entries.empty()) {
        waitingForNextWave_ = true;
        waitTimer_ = wave.interWaveDelay;
        return spawned;
    }

    auto& ss = spawnState_;
    if (ss.entryIdx >= static_cast<int>(wave.entries.size())) {
        waitingForNextWave_ = true;
        waitTimer_ = wave.interWaveDelay;
        return spawned;
    }

    const SpawnEntry& entry = wave.entries[ss.entryIdx];
    if (!ss.entryDelayDone) {
        ss.timer += dt;
        if (ss.timer < entry.startDelay) return spawned;
        ss.entryDelayDone = true;
        ss.timer = 0.f;
    }

    float healthScale = std::pow(scalingFactor_, static_cast<float>(waveIdx_));
    ss.timer += dt;
    while (ss.timer >= entry.interval && ss.spawnedInEntry < entry.count) {
        ss.timer -= entry.interval;
        const EnemyType* base = findEnemyType(entry.enemyTypeId);
        if (base) {
            EnemyType scaled = *base;
            scaled.maxHealth *= healthScale * flatHealthMult_;
            scaled.shieldHp  *= healthScale * flatHealthMult_;  // shield scales too
            spawned.emplace_back(scaled, waypoints);
        }
        ++ss.spawnedInEntry;
    }

    if (ss.spawnedInEntry >= entry.count) {
        ++ss.entryIdx;
        ss.spawnedInEntry = 0;
        ss.timer = 0.f;
        ss.entryDelayDone = false;
    }
    return spawned;
}

} // namespace td
