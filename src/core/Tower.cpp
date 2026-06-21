#include "td/core/Tower.hpp"
#include <limits>

namespace td {

Tower::Tower(TowerType type, Vec2 pos)
    : type_(std::move(type)), pos_(pos),
      currentRange_(type_.range),
      currentDamage_(type_.damage),
      currentFireRate_(type_.fireRate),
      currentProjectileSpeed_(type_.projectileSpeed)
{}

std::optional<Projectile> Tower::update(float dt, const std::vector<Enemy>& enemies) {
    if (cooldown_ > 0.f) { cooldown_ -= dt; return std::nullopt; }
    int idx = pickTarget(enemies);
    if (idx < 0) return std::nullopt;

    cooldown_ = 1.f / currentFireRate_;
    Vec2 ePos  = enemies[idx].position();
    Vec2 dir   = (ePos - pos_).normalized();
    Vec2 vel   = dir * currentProjectileSpeed_;
    return Projectile(pos_, vel, currentDamage_, enemies[idx].id());
}

bool Tower::upgrade() {
    if (maxUpgrade()) return false;
    const auto& tier = type_.upgrades[upgradeLevel_];
    currentDamage_          += tier.damage;
    currentRange_           += tier.range;
    currentFireRate_        += tier.fireRate;
    currentProjectileSpeed_ += tier.projectileSpeed;
    ++upgradeLevel_;
    return true;
}

int Tower::upgradeCost() const {
    if (maxUpgrade()) return 0;
    return type_.upgrades[upgradeLevel_].cost;
}

bool Tower::maxUpgrade() const {
    return upgradeLevel_ >= static_cast<int>(type_.upgrades.size());
}

int Tower::pickTarget(const std::vector<Enemy>& enemies) const {
    int   best  = -1;
    float bestScore = std::numeric_limits<float>::lowest();

    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        const auto& e = enemies[i];
        if (!e.isAlive() || e.reachedGoal()) continue;
        float d = Vec2::distance(pos_, e.position());
        if (d > currentRange_) continue;

        float score = 0.f;
        switch (strategy_) {
            case TargetStrategy::NearestToGoal:
                score = static_cast<float>(e.waypointIndex()) * 1000.f - d;
                break;
            case TargetStrategy::Closest:
                score = -d;
                break;
            case TargetStrategy::Strongest:
                score = e.hp();
                break;
        }
        if (score > bestScore) { bestScore = score; best = i; }
    }
    return best;
}

} // namespace td
