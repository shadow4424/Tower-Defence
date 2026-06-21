#include "td/core/World.hpp"
#include <algorithm>

namespace td {

World::World(Map map, std::vector<WaveDef> waves,
             std::vector<EnemyType> enemyTypes,
             std::vector<TowerType> towerTypes,
             int startMoney, int startLives, float healthScale,
             float enemyHealthMult, bool endlessMode)
    : map_(std::move(map)),
      economy_(startMoney, startLives),
      waves_(std::move(waves), std::move(enemyTypes), healthScale, enemyHealthMult, endlessMode),
      towerTypes_(std::move(towerTypes))
{}

void World::seedEconomy(int money, int lives, int score) {
    economy_.setMoney(money);
    economy_.setLives(lives);
    economy_.setScore(score);
}

void World::start() {
    if (!started_) {
        started_ = true;
        waves_.start();
    }
}

void World::update(float dt) {
    if (!started_ || result_ != GameResult::Ongoing) return;

    // Spawn enemies (assign each a stable id for projectile homing)
    auto spawned = waves_.update(dt, map_.waypoints);
    for (auto& e : spawned) {
        e.setId(nextEnemyId_++);
        enemies_.push_back(std::move(e));
    }

    // Move enemies
    for (auto& e : enemies_) e.update(dt);

    // Enemies that reached goal cost a life
    for (auto& e : enemies_) {
        if (e.reachedGoal() && e.isAlive()) {
            economy_.loseLife();
            e.takeDamage(e.maxHp() * 100.f); // mark dead (no reward for leaks)
        }
    }

    // Towers fire
    for (auto& t : towers_) {
        auto proj = t.update(dt, enemies_);
        if (proj) projectiles_.push_back(std::move(*proj));
    }

    // Home projectiles toward their target, then move them.
    // Homing + projectileSpeed >> enemySpeed guarantees in-range shots always land.
    for (auto& p : projectiles_) {
        Enemy* tgt = findEnemyById(p.targetId());
        if (tgt && tgt->isAlive())
            p.steer(tgt->position() - p.position());
        p.update(dt);
    }

    // Collisions
    HitReport hit = CollisionSystem::processHits(projectiles_, enemies_);
    economy_.addReward(hit.money);
    stats_.moneyEarned   += hit.money;
    stats_.enemiesKilled += hit.kills;
    stats_.damageDealt   += hit.damage;
    stats_.wavesSurvived  = waves_.currentWave();

    pruneDeadAndInactive();

    // Win / lose check
    if (economy_.isGameOver()) {
        result_ = GameResult::Lose;
    } else if (waves_.allWavesComplete() && enemies_.empty()) {
        result_ = GameResult::Win;
    }
}

bool World::placeTower(int col, int row, const std::string& towerTypeId) {
    if (!map_.isBuildable(col, row)) return false;
    const TowerType* tt = findTowerType(towerTypeId);
    if (!tt) return false;
    if (!economy_.spend(tt->baseCost)) return false;
    map_.tiles[row * map_.cols + col] = TileType::Blocked;
    towers_.emplace_back(*tt, map_.gridToWorld(col, row));
    ++stats_.towersBuilt;
    return true;
}

bool World::upgradeTower(int idx) {
    if (idx < 0 || idx >= static_cast<int>(towers_.size())) return false;
    Tower& t = towers_[idx];
    int cost = t.upgradeCost();
    if (cost == 0 || !economy_.spend(cost)) return false;
    return t.upgrade();
}

bool World::sellTower(int idx) {
    if (idx < 0 || idx >= static_cast<int>(towers_.size())) return false;
    Tower& t = towers_[idx];
    int refund = t.type().baseCost / 2;
    economy_.setMoney(economy_.money() + refund);
    // Restore tile
    auto cell = map_.worldToGrid(t.position());
    if (map_.inBounds(cell.col, cell.row))
        map_.tiles[cell.row * map_.cols + cell.col] = TileType::Buildable;
    towers_.erase(towers_.begin() + idx);
    return true;
}

const TowerType* World::findTowerType(const std::string& id) const {
    for (const auto& tt : towerTypes_)
        if (tt.id == id) return &tt;
    return nullptr;
}

Enemy* World::findEnemyById(int id) {
    for (auto& e : enemies_)
        if (e.id() == id) return &e;
    return nullptr;
}

void World::pruneDeadAndInactive() {
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(),
        [](const Enemy& e){ return !e.isAlive() || e.reachedGoal(); }), enemies_.end());
    projectiles_.erase(std::remove_if(projectiles_.begin(), projectiles_.end(),
        [](const Projectile& p){ return !p.isActive(); }), projectiles_.end());
}

} // namespace td
