#include "td/core/Enemy.hpp"

namespace td {

Enemy::Enemy(const EnemyType& type, const std::vector<Vec2>& waypoints)
    : type_(type), waypoints_(&waypoints),
      pos_(waypoints.empty() ? Vec2{} : waypoints[0]),
      hp_(type.maxHealth), shieldHp_(type.shieldHp)
{}

void Enemy::update(float dt) {
    if (!isAlive() || reachedGoal_) return;

    // Regen applies only to real HP, not shield, and can't exceed maxHp
    if (type_.regenRate > 0.f && hp_ < type_.maxHealth)
        hp_ = std::min(hp_ + type_.regenRate * dt, type_.maxHealth);

    if (waypoints_->empty() || waypointIdx_ >= static_cast<int>(waypoints_->size())) {
        reachedGoal_ = true;
        return;
    }
    Vec2  target = (*waypoints_)[waypointIdx_];
    Vec2  dir    = (target - pos_).normalized();
    float dist   = Vec2::distance(pos_, target);
    float step   = type_.speed * dt;
    if (step >= dist) {
        pos_ = target;
        if (++waypointIdx_ >= static_cast<int>(waypoints_->size()))
            reachedGoal_ = true;
    } else {
        pos_ += dir * step;
    }
}

void Enemy::takeDamage(float amount) {
    // Shield absorbs first
    if (shieldHp_ > 0.f) {
        float absorbed = std::min(shieldHp_, amount);
        shieldHp_ -= absorbed;
        amount    -= absorbed;
    }
    if (amount > 0.f) {
        hp_ -= amount;
        if (hp_ < 0.f) hp_ = 0.f;
    }
}

} // namespace td
