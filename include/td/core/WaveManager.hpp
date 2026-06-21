#pragma once
#include "td/core/Enemy.hpp"
#include <string>
#include <vector>

namespace td {

struct SpawnEntry {
    std::string enemyTypeId;
    int   count{1};
    float interval{1.5f};
    float startDelay{0.f};
};

struct WaveDef {
    std::vector<SpawnEntry> entries;
    float interWaveDelay{5.f};
};

class WaveManager {
public:
    WaveManager(std::vector<WaveDef> waves, std::vector<EnemyType> enemyTypes,
                float scalingFactor = 1.15f, float flatHealthMult = 1.f,
                bool endlessMode = false);

    std::vector<Enemy> update(float dt, const std::vector<Vec2>& waypoints);

    // In endless mode this never returns true; caller uses economy.isGameOver() instead.
    bool allWavesComplete() const;
    bool waveInProgress()   const;
    bool isEndless()        const { return endless_; }

    int  currentWave()  const { return waveIdx_; }
    // Returns INT_MAX in endless mode — UI should show "∞".
    int  totalWaves()   const;

    void start();

private:
    std::vector<WaveDef>   waves_;          // may grow in endless mode
    std::vector<EnemyType> enemyTypes_;
    float                  scalingFactor_;
    float                  flatHealthMult_;
    bool                   endless_;
    int                    waveIdx_{-1};
    bool                   started_{false};
    bool                   waitingForNextWave_{false};
    float                  waitTimer_{0.f};

    struct SpawnState {
        int   entryIdx{0};
        int   spawnedInEntry{0};
        float timer{0.f};
        bool  entryDelayDone{false};
    };
    SpawnState spawnState_;

    const EnemyType* findEnemyType(const std::string& id) const;
    void advanceToNextWave();
    // Procedurally generate the next endless wave.
    WaveDef generateEndlessWave(int generationIndex) const;
};

} // namespace td
