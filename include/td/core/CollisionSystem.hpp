#pragma once
#include "td/core/Projectile.hpp"
#include "td/core/Enemy.hpp"
#include <vector>

namespace td {

struct HitReport {
    int money{0};    // bounty from kills this frame
    int kills{0};    // enemies killed this frame
    int damage{0};   // total damage applied this frame
};

class CollisionSystem {
public:
    static HitReport processHits(std::vector<Projectile>& projectiles,
                                 std::vector<Enemy>&      enemies);
};

} // namespace td
