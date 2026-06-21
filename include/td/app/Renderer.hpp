#pragma once
#include "td/core/World.hpp"
#include "td/app/ResourceManager.hpp"
#include "td/app/Theme.hpp"
#include <string>
#include <vector>

namespace td {

struct RenderConfig {
    int screenW{1280};
    int screenH{720};
    int hudHeight{96};
};

class Renderer {
public:
    Renderer(const RenderConfig& cfg, ResourceManager& res);

    void setTheme(const Theme& t) { theme_ = t; }
    const Theme& theme() const { return theme_; }

    void drawMap(const Map& map) const;
    void drawEnemies(const std::vector<Enemy>& enemies) const;
    void drawTowers(const std::vector<Tower>& towers, int selectedIdx) const;
    void drawProjectiles(const std::vector<Projectile>& projectiles) const;
    void drawHUD(const Economy& economy, const WaveManager& waves,
                 const std::vector<TowerType>& towerTypes,
                 int selectedTypeIdx, bool paused, float speed,
                 bool endless = false) const;

    void drawPlacementGhost(Vec2 worldPos, const Map& map,
                            const TowerType& type, const Economy& economy) const;
    void drawTowerInfo(const Tower& t) const;

    void drawOverlay(const std::string& title, const std::string& subtitle,
                     const std::string& instruction) const;
    // End screen with a run-statistics panel.
    void drawEndScreen(const std::string& title, const GameStats& stats,
                       const std::string& instruction) const;

    void drawFps() const;

    int hudHeight() const { return cfg_.hudHeight; }

private:
    RenderConfig     cfg_;
    ResourceManager& res_;
    Theme            theme_{Theme::fromSettings(Settings{})};

    void drawStatPanel(int x, int y, int w, const char* label,
                       const char* value, Color accent) const;
};

} // namespace td
