#pragma once
#include "td/core/Vec2.hpp"
#include <string>
#include <vector>

namespace td {

struct EnemyType {
    std::string id;
    float       maxHealth{100.f};
    float       speed{80.f};
    float       radius{14.f};
    int         reward{10};
    unsigned char r{200}, g{50}, b{50}, a{255};

    // Boss abilities — zero means disabled
    float shieldHp{0.f};     // absorbs this much damage before real HP is touched
    float regenRate{0.f};    // HP regenerated per second (applied to real HP only)
    bool  isBoss{false};
};

class Enemy {
public:
    Enemy(const EnemyType& type, const std::vector<Vec2>& waypoints);

    void update(float dt);
    void takeDamage(float amount);

    bool isAlive()      const { return hp_ > 0.f; }
    bool reachedGoal()  const { return reachedGoal_; }

    Vec2  position()    const { return pos_; }
    float hp()          const { return hp_; }
    float maxHp()       const { return type_.maxHealth; }
    float shield()      const { return shieldHp_; }
    float maxShield()   const { return type_.shieldHp; }
    float radius()      const { return type_.radius; }
    int   reward()      const { return type_.reward; }
    bool  isBoss()      const { return type_.isBoss; }
    const EnemyType& type() const { return type_; }

    int  waypointIndex() const { return waypointIdx_; }
    int  id()            const { return id_; }
    void setId(int id)         { id_ = id; }

private:
    EnemyType                type_;
    const std::vector<Vec2>* waypoints_;
    Vec2  pos_;
    float hp_;
    float shieldHp_;
    int   waypointIdx_{1};
    int   id_{-1};
    bool  reachedGoal_{false};
};

} // namespace td
