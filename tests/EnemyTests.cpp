#include <gtest/gtest.h>
#include "td/core/Enemy.hpp"

using td::Enemy, td::EnemyType, td::Vec2;

static EnemyType makeType(float health = 100.f, float speed = 100.f) {
    EnemyType t;
    t.id = "test"; t.maxHealth = health; t.speed = speed; t.radius = 10.f; t.reward = 5;
    return t;
}

static std::vector<Vec2> straightPath() {
    return {{0.f, 0.f}, {200.f, 0.f}};
}

TEST(Enemy, StartsAtSpawn) {
    auto path = straightPath();
    Enemy e(makeType(), path);
    EXPECT_FLOAT_EQ(e.position().x, 0.f);
    EXPECT_FLOAT_EQ(e.position().y, 0.f);
}

TEST(Enemy, MovesAlongPath) {
    auto path = straightPath();
    Enemy e(makeType(100.f, 100.f), path);
    e.update(0.5f);
    EXPECT_GT(e.position().x, 0.f);
    EXPECT_FALSE(e.reachedGoal());
}

TEST(Enemy, ReachesGoal) {
    auto path = straightPath();
    Enemy e(makeType(100.f, 1000.f), path);
    e.update(1.f);
    EXPECT_TRUE(e.reachedGoal());
}

TEST(Enemy, TakeDamage) {
    auto path = straightPath();
    Enemy e(makeType(100.f), path);
    e.takeDamage(40.f);
    EXPECT_FLOAT_EQ(e.hp(), 60.f);
    EXPECT_TRUE(e.isAlive());
}

TEST(Enemy, DiesFromDamage) {
    auto path = straightPath();
    Enemy e(makeType(100.f), path);
    e.takeDamage(100.f);
    EXPECT_FALSE(e.isAlive());
}

TEST(Enemy, HpClampsAtZero) {
    auto path = straightPath();
    Enemy e(makeType(50.f), path);
    e.takeDamage(200.f);
    EXPECT_FLOAT_EQ(e.hp(), 0.f);
}

TEST(Enemy, ShieldAbsorbsDamageFirst) {
    auto path = straightPath();
    EnemyType t = makeType(100.f);
    t.shieldHp = 50.f;
    Enemy e(t, path);
    EXPECT_FLOAT_EQ(e.shield(), 50.f);
    e.takeDamage(30.f);
    EXPECT_FLOAT_EQ(e.shield(), 20.f);
    EXPECT_FLOAT_EQ(e.hp(), 100.f);   // HP untouched
    e.takeDamage(40.f);               // 20 shield absorbed, 20 goes to HP
    EXPECT_FLOAT_EQ(e.shield(), 0.f);
    EXPECT_FLOAT_EQ(e.hp(), 80.f);
}

TEST(Enemy, RegenHealsHpOverTime) {
    auto path = straightPath();
    EnemyType t = makeType(100.f);
    t.regenRate = 10.f;
    Enemy e(t, path);
    e.takeDamage(40.f);
    EXPECT_FLOAT_EQ(e.hp(), 60.f);
    e.update(2.f);   // 2s * 10/s = 20 regen → 80 HP
    EXPECT_NEAR(e.hp(), 80.f, 0.01f);
}

TEST(Enemy, RegenCapsAtMaxHp) {
    auto path = straightPath();
    EnemyType t = makeType(100.f);
    t.regenRate = 100.f;
    Enemy e(t, path);
    e.takeDamage(20.f);
    e.update(5.f);   // would regen 500 HP but capped at 100
    EXPECT_FLOAT_EQ(e.hp(), 100.f);
}
