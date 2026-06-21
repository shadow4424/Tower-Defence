#pragma once
#include "td/core/Vec2.hpp"
#include "td/core/Projectile.hpp"
#include "td/core/Enemy.hpp"
#include <string>
#include <vector>
#include <optional>

namespace td {

/// Stat deltas applied when a tower is upgraded to this tier.
/// Values are additive on top of the tower's current stats.
struct TowerUpgradeTier {
    float damage{0.f};
    float range{0.f};
    float fireRate{0.f};        // shots per second added
    float projectileSpeed{0.f};
    int   cost{0};              // gold required to purchase this upgrade
};

/// Static definition of a tower type, loaded from configuration.
/// Shared across all placed instances of the same tower.
struct TowerType {
    std::string id;
    std::string name;
    int         baseCost{100};
    float       range{150.f};
    float       damage{25.f};
    float       fireRate{1.f};          // shots per second at base tier
    float       projectileSpeed{300.f};
    float       radius{20.f};           // collision/visual radius in pixels
    unsigned char r{50}, g{150}, b{200}, a{255};  // RGBA tint for the renderer
    std::vector<TowerUpgradeTier> upgrades;        // sequential tiers, max 2
};

/// Determines which enemy in range the tower prioritises.
enum class TargetStrategy {
    NearestToGoal,  // prefer the enemy furthest along the path (default)
    Closest,        // prefer the enemy nearest to this tower
    Strongest,      // prefer the enemy with the most remaining health
};

/// A placed tower instance. Tracks its own cooldown and upgrade level,
/// and emits a Projectile each time it fires.
class Tower {
public:
    explicit Tower(TowerType type, Vec2 pos);

    /// Advances the tower by dt seconds. Returns a fired Projectile if the
    /// cooldown expired and a valid target was in range; otherwise nullopt.
    std::optional<Projectile> update(float dt, const std::vector<Enemy>& enemies);

    /// Applies the next upgrade tier and returns true; returns false if already at max tier.
    bool upgrade();

    Vec2  position()    const { return pos_; }
    float range()       const { return currentRange_; }
    float damage()      const { return currentDamage_; }
    float fireRate()    const { return currentFireRate_; }
    int   upgradeLevel()const { return upgradeLevel_; }
    /// Gold cost of the next upgrade; 0 if already at max tier.
    int   upgradeCost() const;
    bool  maxUpgrade()  const;
    const TowerType& type() const { return type_; }

    void setStrategy(TargetStrategy s) { strategy_ = s; }

private:
    TowerType      type_;
    Vec2           pos_;
    float          currentRange_;
    float          currentDamage_;
    float          currentFireRate_;
    float          currentProjectileSpeed_;
    int            upgradeLevel_{0};
    float          cooldown_{0.f};  // seconds remaining until next shot is allowed
    TargetStrategy strategy_{TargetStrategy::NearestToGoal};

    /// Returns the index into enemies of the chosen target, or -1 if none in range.
    int pickTarget(const std::vector<Enemy>& enemies) const;
};

} // namespace td
