#include <gtest/gtest.h>
#include "td/core/WaveManager.hpp"

using namespace td;

static EnemyType makeEt(const std::string& id = "basic") {
    EnemyType et; et.id = id; et.maxHealth = 50.f; et.speed = 100.f;
    et.radius = 10.f; et.reward = 5;
    return et;
}

static std::vector<WaveDef> makeWaves(int n = 2) {
    std::vector<WaveDef> waves(n);
    for (auto& w : waves) {
        SpawnEntry e; e.enemyTypeId = "basic"; e.count = 3; e.interval = 0.1f;
        w.entries.push_back(e);
        w.interWaveDelay = 0.1f;
    }
    return waves;
}

TEST(WaveManager, StartBeginsSpawning) {
    WaveManager wm(makeWaves(), {makeEt()});
    wm.start();
    EXPECT_FALSE(wm.allWavesComplete());
    EXPECT_TRUE(wm.waveInProgress());
}

TEST(WaveManager, SpawnsCorrectCount) {
    std::vector<Vec2> path = {{0.f,0.f},{100.f,0.f}};
    WaveManager wm(makeWaves(1), {makeEt()});
    wm.start();
    int total = 0;
    for (float t = 0.f; t < 5.f; t += 0.05f) {
        auto spawned = wm.update(0.05f, path);
        total += static_cast<int>(spawned.size());
    }
    EXPECT_EQ(total, 3);
}

TEST(WaveManager, AllWavesCompleteAfterEnd) {
    std::vector<Vec2> path = {{0.f,0.f},{100.f,0.f}};
    WaveManager wm(makeWaves(1), {makeEt()});
    wm.start();
    for (float t = 0.f; t < 10.f; t += 0.1f)
        wm.update(0.1f, path);
    EXPECT_TRUE(wm.allWavesComplete());
}

TEST(WaveManager, TotalWavesCount) {
    WaveManager wm(makeWaves(5), {makeEt()});
    EXPECT_EQ(wm.totalWaves(), 5);
}

TEST(WaveManager, EndlessModeNeverCompletes) {
    std::vector<Vec2> path = {{0.f,0.f},{100.f,0.f}};
    WaveManager wm(makeWaves(1), {makeEt()}, 1.15f, 1.f, true);
    wm.start();
    for (float t = 0.f; t < 15.f; t += 0.1f) wm.update(0.1f, path);
    EXPECT_FALSE(wm.allWavesComplete());   // endless never completes
    EXPECT_EQ(wm.totalWaves(), INT_MAX);
    EXPECT_GT(wm.currentWave(), 0);       // has advanced past the first wave
}

TEST(WaveManager, EndlessModeGeneratesWaves) {
    std::vector<Vec2> path = {{0.f,0.f},{100.f,0.f}};
    // One very short defined wave; then endless generates more
    WaveManager wm(makeWaves(1), {makeEt()}, 1.15f, 1.f, true);
    wm.start();
    int total = 0;
    for (float t = 0.f; t < 30.f; t += 0.05f)
        total += static_cast<int>(wm.update(0.05f, path).size());
    EXPECT_GT(total, 3);   // more than the one defined wave's worth of enemies
}

// Spawn one enemy per wave and capture its scaled health.
static float firstSpawnHealth(WaveManager& wm, const std::vector<Vec2>& path) {
    for (int i = 0; i < 200; ++i) {
        auto s = wm.update(0.05f, path);
        if (!s.empty()) return s.front().maxHp();
    }
    return -1.f;
}

TEST(WaveManager, HealthScalesPerWaveWithoutCompounding) {
    std::vector<Vec2> path = {{0.f,0.f},{100.f,0.f}};
    // base health 50, scaling 1.2; one enemy per wave, short delay
    std::vector<WaveDef> waves(3);
    for (auto& w : waves) {
        SpawnEntry e; e.enemyTypeId = "basic"; e.count = 1; e.interval = 0.05f;
        w.entries.push_back(e); w.interWaveDelay = 0.05f;
    }
    WaveManager wm(std::move(waves), {makeEt()}, 1.2f);
    wm.start();

    float w0 = firstSpawnHealth(wm, path);   // wave idx 0 -> 50 * 1.2^0 = 50
    float w1 = firstSpawnHealth(wm, path);   // wave idx 1 -> 50 * 1.2^1 = 60
    float w2 = firstSpawnHealth(wm, path);   // wave idx 2 -> 50 * 1.2^2 = 72

    EXPECT_NEAR(w0, 50.f, 0.5f);
    EXPECT_NEAR(w1, 60.f, 0.5f);
    EXPECT_NEAR(w2, 72.f, 0.5f);   // NOT compounded (would be 50*1.2^(1+2+3)=~149)
}
