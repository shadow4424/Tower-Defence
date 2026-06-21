#include <gtest/gtest.h>
#include "td/core/CollisionSystem.hpp"

using namespace td;

static EnemyType makeEnemyType(float health, float radius) {
    EnemyType t; t.id = "t"; t.maxHealth = health; t.speed = 1.f;
    t.radius = radius; t.reward = 10;
    return t;
}

static std::vector<Vec2> dummyPath() { return {{0.f, 0.f}, {1000.f, 0.f}}; }

TEST(Collision, HitDealssDamage) {
    std::vector<Vec2> path = dummyPath();
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(100.f, 15.f), path);

    std::vector<Projectile> projs;
    // Projectile right on enemy
    projs.emplace_back(Vec2{0.f, 0.f}, Vec2{0.f, 0.f}, 30.f, 0);

    CollisionSystem::processHits(projs, enemies);
    EXPECT_FLOAT_EQ(enemies[0].hp(), 70.f);
    EXPECT_FALSE(projs[0].isActive());
}

TEST(Collision, KillEarnsReward) {
    std::vector<Vec2> path = dummyPath();
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(20.f, 15.f), path);

    std::vector<Projectile> projs;
    projs.emplace_back(Vec2{0.f, 0.f}, Vec2{0.f, 0.f}, 50.f, 0);

    auto report = CollisionSystem::processHits(projs, enemies);
    EXPECT_EQ(report.money, 10);
    EXPECT_EQ(report.kills, 1);
    EXPECT_GT(report.damage, 0);
    EXPECT_FALSE(enemies[0].isAlive());
}

TEST(Collision, MissDoesNothing) {
    std::vector<Vec2> path = dummyPath();
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(100.f, 15.f), path);

    std::vector<Projectile> projs;
    // Far away
    projs.emplace_back(Vec2{500.f, 0.f}, Vec2{0.f, 0.f}, 30.f, 0);

    CollisionSystem::processHits(projs, enemies);
    EXPECT_FLOAT_EQ(enemies[0].hp(), 100.f);
    EXPECT_TRUE(projs[0].isActive());
}
