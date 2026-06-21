#include "td/core/CollisionSystem.hpp"

namespace td {

HitReport CollisionSystem::processHits(std::vector<Projectile>& projectiles,
                                       std::vector<Enemy>&      enemies) {
    HitReport report;
    for (auto& proj : projectiles) {
        if (!proj.isActive()) continue;
        for (auto& enemy : enemies) {
            if (!enemy.isAlive()) continue;
            float dist = Vec2::distance(proj.position(), enemy.position());
            if (dist <= enemy.radius() + 4.f) {   // +4 = projectile radius margin
                float before = enemy.hp();
                enemy.takeDamage(proj.damage());
                report.damage += static_cast<int>(before - enemy.hp());
                proj.deactivate();
                if (!enemy.isAlive()) {
                    report.money += enemy.reward();
                    report.kills += 1;
                }
                break;
            }
        }
    }
    return report;
}

} // namespace td
