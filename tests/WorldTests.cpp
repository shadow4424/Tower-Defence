#include <gtest/gtest.h>
#include "td/core/World.hpp"
#include "td/core/Map.hpp"

using namespace td;

static Map straightMap() {
    // 5x3 grid: path along row 1, buildable above/below
    return Map::loadFromString(R"({
      "tileSize": 64,
      "grid": [".....", "S###G", "....."],
      "waypoints": [[0,1],[4,1]]
    })");
}

static EnemyType slowWeakEnemy() {
    EnemyType e; e.id = "basic"; e.maxHealth = 40.f; e.speed = 30.f;
    e.radius = 14.f; e.reward = 10;
    return e;
}

static TowerType strongTower() {
    TowerType t; t.id = "t"; t.name = "T"; t.baseCost = 50;
    t.range = 300.f; t.damage = 50.f; t.fireRate = 3.f; t.projectileSpeed = 400.f;
    t.radius = 18.f;
    return t;
}

static std::vector<WaveDef> oneEnemyWave() {
    WaveDef w; SpawnEntry e; e.enemyTypeId = "basic"; e.count = 1; e.interval = 0.1f;
    w.entries.push_back(e); w.interWaveDelay = 1.f;
    return {w};
}

TEST(World, HomingShotAlwaysHitsMovingEnemy) {
    World w(straightMap(), oneEnemyWave(), {slowWeakEnemy()}, {strongTower()}, 200, 20);
    // Tower at (col1,row0) — above the path, well within range
    ASSERT_TRUE(w.placeTower(1, 0, "t"));
    w.start();

    int startMoney = w.economy().money();
    // Run ~6 seconds of simulation; the homing projectile must catch & kill the enemy
    for (int i = 0; i < 360; ++i) w.update(1.f / 60.f);

    // Enemy killed → reward earned (money rose) and no enemy leaked a life
    EXPECT_GT(w.economy().money(), startMoney);
    EXPECT_EQ(w.economy().lives(), 20);

    // Run statistics were tracked
    EXPECT_EQ(w.stats().towersBuilt, 1);
    EXPECT_GE(w.stats().enemiesKilled, 1);
    EXPECT_GT(w.stats().damageDealt, 0);
}

TEST(World, HealthScaleConstructsHarderEnemies) {
    // Higher healthScale must not crash and should still allow a win path
    World w(straightMap(), oneEnemyWave(), {slowWeakEnemy()}, {strongTower()},
            200, 20, 1.25f);
    ASSERT_TRUE(w.placeTower(1, 0, "t"));
    w.start();
    for (int i = 0; i < 600; ++i) w.update(1.f / 60.f);
    EXPECT_GE(w.stats().enemiesKilled, 1);
}

TEST(World, EnemyLeakCostsLifeWhenNoTower) {
    World w(straightMap(), oneEnemyWave(), {slowWeakEnemy()}, {strongTower()}, 200, 20);
    w.start();
    for (int i = 0; i < 1200; ++i) w.update(1.f / 60.f);
    EXPECT_LT(w.economy().lives(), 20);   // enemy reached the goal
}
