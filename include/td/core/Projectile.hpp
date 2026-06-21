#pragma once
#include "td/core/Vec2.hpp"

namespace td {

class Projectile {
public:
    Projectile(Vec2 pos, Vec2 velocity, float damage, int targetId)
        : pos_(pos), vel_(velocity), damage_(damage),
          speed_(velocity.length()), targetId_(targetId) {}

    void update(float dt) {
        pos_ += vel_ * dt;
        life_ -= dt;
        if (life_ <= 0.f) active_ = false;
    }

    // Re-aim the projectile (homing): keeps constant speed toward a new direction
    void steer(Vec2 dir) { vel_ = dir.normalized() * speed_; }

    Vec2  position()  const { return pos_; }
    float damage()    const { return damage_; }
    float speed()     const { return speed_; }
    int   targetId()  const { return targetId_; }   // enemy id this projectile is homing
    bool  isActive()  const { return active_; }
    void  deactivate()      { active_ = false; }

private:
    Vec2  pos_;
    Vec2  vel_;
    float damage_;
    float speed_;
    int   targetId_;
    float life_{4.f};     // seconds before the projectile expires (miss safety net)
    bool  active_{true};
};

} // namespace td
