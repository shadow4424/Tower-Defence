/// Unit tests for Tower firing logic, cooldown behaviour, and upgrade mechanics.
#include <gtest/gtest.h>
#include "td/core/Tower.hpp"

using namespace td;

static TowerType makeTowerType() {
    TowerType tt;
    tt.id = "t"; tt.name = "Test"; tt.baseCost = 100;
    tt.range = 200.f; tt.damage = 25.f; tt.fireRate = 2.f;
    tt.projectileSpeed = 300.f; tt.radius = 18.f;
    TowerUpgradeTier tier; tier.damage = 10.f; tier.range = 20.f;
    tier.fireRate = 0.5f; tier.projectileSpeed = 50.f; tier.cost = 75;
    tt.upgrades.push_back(tier);
    return tt;
}

static EnemyType makeEnemyType() {
    EnemyType et; et.id = "e"; et.maxHealth = 100.f; et.speed = 1.f;
    et.radius = 14.f; et.reward = 10;
    return et;
}

static std::vector<Vec2> dummyPath() { return {{0.f, 0.f}, {1000.f, 0.f}}; }

TEST(Tower, FiresWhenEnemyInRange) {
    Tower t(makeTowerType(), Vec2{100.f, 0.f});
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(), dummyPath());

    // Large dt ensures the initial cooldown is expired on the first update.
    auto proj = t.update(2.f, enemies);
    EXPECT_TRUE(proj.has_value());
}

TEST(Tower, DoesNotFireOutOfRange) {
    Tower t(makeTowerType(), Vec2{1000.f, 0.f}); // enemy spawns at origin, well outside range
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(), dummyPath());

    auto proj = t.update(2.f, enemies);
    EXPECT_FALSE(proj.has_value());
}

TEST(Tower, CooldownPreventsRapidFire) {
    Tower t(makeTowerType(), Vec2{100.f, 0.f});
    std::vector<Enemy> enemies;
    enemies.emplace_back(makeEnemyType(), dummyPath());

    auto p1 = t.update(2.f, enemies);    // fires; resets cooldown to 1/fireRate
    EXPECT_TRUE(p1.has_value());
    auto p2 = t.update(0.01f, enemies);  // 0.01s << cooldown period, must not fire
    EXPECT_FALSE(p2.has_value());
}

TEST(Tower, UpgradeIncreasesStats) {
    Tower t(makeTowerType(), Vec2{0.f, 0.f});
    float rangeBefore = t.range();
    float dmgBefore   = t.damage();
    EXPECT_TRUE(t.upgrade());
    EXPECT_GT(t.range(),  rangeBefore);
    EXPECT_GT(t.damage(), dmgBefore);
}

TEST(Tower, MaxUpgradeReturnsFalse) {
    Tower t(makeTowerType(), Vec2{0.f, 0.f});
    t.upgrade();                 // only one tier available
    EXPECT_FALSE(t.upgrade());   // no more tiers
    EXPECT_TRUE(t.maxUpgrade());
}
