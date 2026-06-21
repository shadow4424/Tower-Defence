#pragma once
#include "td/core/World.hpp"
#include "td/core/ConfigLoader.hpp"
#include "td/core/SaveSystem.hpp"
#include "td/core/Settings.hpp"
#include "td/app/Renderer.hpp"
#include "td/app/InputHandler.hpp"
#include "td/app/AudioManager.hpp"
#include "td/app/ResourceManager.hpp"
#include "td/app/Theme.hpp"
#include "td/app/Menu.hpp"
#include <string>
#include <vector>
#include <memory>

namespace td {

enum class GameState { Menu, Playing, Paused, Win, GameOver };

class Game {
public:
    Game();
    ~Game();

    void run();

private:
    static constexpr int   kScreenW   = 1280;
    static constexpr int   kScreenH   = 720;

    std::vector<TowerType>   towerTypes_;
    std::vector<EnemyType>   enemyTypes_;
    std::vector<std::string> levelFiles_;
    std::vector<std::string> levelNames_;

    // Per-session
    int                      levelIdx_{0};
    bool                     isEndless_{false};
    std::string              currentPlayer_{"Player"};
    int                      selectedTowerType_{0};
    int                      hoveredTowerIdx_{-1};
    float                    gameSpeed_{1.f};
    bool                     quit_{false};
    GameState                state_{GameState::Menu};
    std::unique_ptr<World>   world_;

    Settings        settings_;
    Theme           theme_;

    ResourceManager     res_;
    AudioManager        audio_;
    Renderer            renderer_;
    InputHandler        input_;
    SaveSystem          save_;
    std::unique_ptr<Menu> menu_;

    void startLevel(int idx, const std::string& playerName);
    void startEndless(const std::string& playerName);
    void recordScore();
    void handleInput();
    void updateGame(float dt);
    void render();
    void returnToMenu();

    void onPlaceTower(int col, int row);
    void onUpgradeTower(int idx);
    void onSellTower(int idx);
    int  hoveredTowerAt(Vec2 worldPos) const;
    Map  buildFallbackMap() const;
};

} // namespace td
