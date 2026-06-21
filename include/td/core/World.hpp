#pragma once
#include "td/core/Map.hpp"
#include "td/core/Enemy.hpp"
#include "td/core/Tower.hpp"
#include "td/core/Projectile.hpp"
#include "td/core/WaveManager.hpp"
#include "td/core/Economy.hpp"
#include "td/core/CollisionSystem.hpp"
#include "td/core/GameStats.hpp"
#include <vector>
#include <optional>
#include <string>

namespace td {

enum class GameResult { Ongoing, Win, Lose };

class World {
public:
    World(Map map, std::vector<WaveDef> waves,
          std::vector<EnemyType> enemyTypes,
          std::vector<TowerType> towerTypes,
          int startMoney, int startLives,
          float healthScale = 1.15f, float enemyHealthMult = 1.f,
          bool endlessMode = false);

    // Seed the economy before start() — used to carry money/lives/score between
    // levels in a continuous run.
    void seedEconomy(int money, int lives, int score);

    void start();                           // begin wave spawning
    void update(float dt);

    // Returns false if can't afford or cell not buildable
    bool placeTower(int col, int row, const std::string& towerTypeId);
    bool upgradeTower(int towerIdx);
    bool sellTower(int towerIdx);

    const Map&                  map()        const { return map_; }
    const std::vector<Enemy>&   enemies()    const { return enemies_; }
    const std::vector<Tower>&   towers()     const { return towers_; }
    const std::vector<Projectile>& projectiles() const { return projectiles_; }
    const Economy&              economy()    const { return economy_; }
    const WaveManager&          waves()      const { return waves_; }
    GameResult                  result()     const { return result_; }

    const std::vector<TowerType>& towerTypes() const { return towerTypes_; }
    const TowerType* findTowerType(const std::string& id) const;

    const GameStats& stats()    const { return stats_; }
    bool             isEndless() const { return waves_.isEndless(); }

private:
    Map                    map_;
    std::vector<Enemy>     enemies_;
    std::vector<Tower>     towers_;
    std::vector<Projectile> projectiles_;
    Economy                economy_;
    WaveManager            waves_;
    std::vector<TowerType> towerTypes_;
    GameStats              stats_;
    GameResult             result_{GameResult::Ongoing};
    bool                   started_{false};
    int                    nextEnemyId_{0};

    void pruneDeadAndInactive();
    Enemy* findEnemyById(int id);
};

} // namespace td
