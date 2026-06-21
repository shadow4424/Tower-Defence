#include "td/app/Renderer.hpp"
#include <raylib.h>
#include <string>
#include <cctype>

namespace td {

static Color rgb(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255) {
    return {r, g, b, a};
}

Renderer::Renderer(const RenderConfig& cfg, ResourceManager& res)
    : cfg_(cfg), res_(res) {}

void Renderer::drawMap(const Map& map) const {
    const Theme& T = theme_;
    float ts = map.tileSize;
    for (int row = 0; row < map.rows; ++row) {
        for (int col = 0; col < map.cols; ++col) {
            Color c;
            switch (map.at(col, row)) {
                case TileType::Buildable: c = ((col + row) & 1) ? T.grass : T.grassAlt; break;
                case TileType::Path:      c = T.path;    break;
                case TileType::Blocked:   c = T.blocked; break;
                case TileType::Spawn:     c = T.spawn;   break;
                case TileType::Goal:      c = T.goal;    break;
            }
            DrawRectangle(col * ts, row * ts, ts, ts, c);
            if (map.at(col, row) == TileType::Path)
                DrawRectangleLinesEx({col * ts, row * ts, ts, ts}, 1.f, T.pathEdge);
        }
    }
    for (int i = 0; i + 1 < (int)map.waypoints.size(); ++i)
        DrawLineEx({map.waypoints[i].x, map.waypoints[i].y},
                   {map.waypoints[i+1].x, map.waypoints[i+1].y}, 4.f, {0, 0, 0, 40});
    if (!map.waypoints.empty()) {
        Vec2 s = map.spawnPoint(), g = map.goalPoint();
        DrawCircle(s.x, s.y, 10.f, T.spawn); DrawCircleLines(s.x, s.y, 10.f, BLACK);
        DrawPoly({g.x, g.y}, 6, 12.f, 0.f, T.goal); DrawCircleLines(g.x, g.y, 12.f, BLACK);
    }
}

void Renderer::drawEnemies(const std::vector<Enemy>& enemies) const {
    const Theme& T = theme_;
    for (const auto& e : enemies) {
        if (!e.isAlive()) continue;
        auto p = e.position();
        float r = e.radius();
        auto& t = e.type();
        DrawCircle(p.x + 2, p.y + 3, r, {0, 0, 0, 60});
        DrawCircle(p.x, p.y, r, rgb(t.r, t.g, t.b));
        DrawCircleLines(p.x, p.y, r, BLACK);
        if (T.highContrast) DrawCircleLines(p.x, p.y, r - 1, BLACK);

        // Boss crown ring
        if (e.isBoss())
            DrawCircleLines(p.x, p.y, r + 4.f, {255, 220, 50, 200});

        // Redundant letter coding (accessibility): never rely on colour alone
        if (T.enemyMarkers && !t.id.empty()) {
            char m = (char)std::toupper((unsigned char)t.id[0]);
            char s[2] = {m, 0};
            int fs = (int)(r * 1.2f);
            int tw = MeasureText(s, fs);
            DrawText(s, (int)(p.x - tw / 2.f), (int)(p.y - fs / 2.f), fs, WHITE);
        }

        float bw = r * 2.f, bx = p.x - r;
        float by = p.y - r - 9.f;
        // Shield bar (blue) above the HP bar
        if (e.maxShield() > 0.f) {
            float sf = e.shield() / e.maxShield();
            DrawRectangle(bx, by, bw, 4.f, {20, 20, 60, 200});
            DrawRectangle(bx, by, bw * sf, 4.f, {80, 160, 255, 230});
            by += 6.f;
        }
        float frac = e.hp() / e.maxHp();
        DrawRectangle(bx, by, bw, 4.f, {40, 0, 0, 220});
        Color hpc = frac > 0.5f ? T.good
                  : frac > 0.25f ? Color{230, 200, 50, 230}
                                 : T.danger;
        DrawRectangle(bx, by, bw * frac, 4.f, hpc);
    }
}

void Renderer::drawTowers(const std::vector<Tower>& towers, int selectedIdx) const {
    const Theme& T = theme_;
    for (int i = 0; i < (int)towers.size(); ++i) {
        const auto& t = towers[i];
        auto p = t.position();
        auto& tt = t.type();
        float r = tt.radius;
        if (i == selectedIdx)
            DrawCircle(p.x, p.y, t.range(), {255, 255, 255, 28});
        DrawCircle(p.x, p.y, r + 3.f, {0, 0, 0, 90});
        DrawCircle(p.x, p.y, r, rgb(tt.r, tt.g, tt.b));
        DrawCircle(p.x, p.y, r * 0.45f, {255, 255, 255, 70});
        DrawCircleLines(p.x, p.y, r, BLACK);
        for (int u = 0; u < t.upgradeLevel(); ++u)
            DrawCircle(p.x - r + 5.f + u * 8.f, p.y - r - 5.f, 3.f, T.gold);
    }
}

void Renderer::drawProjectiles(const std::vector<Projectile>& projectiles) const {
    const Theme& T = theme_;
    for (const auto& p : projectiles) {
        if (!p.isActive()) continue;
        auto pos = p.position();
        if (!T.reducedMotion)
            DrawCircle(pos.x, pos.y, 5.f, {255, 240, 150, 180});   // glow
        DrawCircle(pos.x, pos.y, 3.f, T.gold);
    }
}

void Renderer::drawPlacementGhost(Vec2 worldPos, const Map& map,
                                  const TowerType& type, const Economy& economy) const {
    if (worldPos.y > cfg_.screenH - cfg_.hudHeight) return;
    int col = (int)(worldPos.x / map.tileSize);
    int row = (int)(worldPos.y / map.tileSize);
    bool ok = map.isBuildable(col, row) && economy.canAfford(type.baseCost);
    Vec2 c = map.gridToWorld(col, row);
    Color tint = ok ? Color{80, 230, 120, 90} : Color{230, 80, 80, 90};
    float ts = map.tileSize;
    DrawRectangle(col * ts, row * ts, ts, ts, tint);
    DrawCircleLines(c.x, c.y, type.range, ok ? Color{255,255,255,120} : Color{230,80,80,140});
    DrawCircle(c.x, c.y, type.radius, {type.r, type.g, type.b, 150});
}

void Renderer::drawTowerInfo(const Tower& t) const {
    const Theme& T = theme_;
    auto p = t.position();
    DrawCircle(p.x, p.y, t.range(), {255, 255, 255, 28});
    DrawCircleLines(p.x, p.y, t.range(), {255, 255, 255, 110});

    int pw = 168, ph = t.maxUpgrade() ? 70 : 88;
    int px = (int)(p.x + t.type().radius + 8);
    int py = (int)(p.y - ph / 2);
    if (px + pw > cfg_.screenW) px = (int)(p.x - t.type().radius - 8 - pw);
    if (py < 4) py = 4;
    DrawRectangle(px, py, pw, ph, T.panel);
    DrawRectangleLinesEx({(float)px, (float)py, (float)pw, (float)ph}, 1.f, T.panelEdge);
    DrawText(t.type().name.c_str(), px + 8, py + 6, T.fs(16), T.text);
    DrawText(TextFormat("Dmg %.0f", t.damage()),  px + 8,  py + 26, T.fs(13), T.textDim);
    DrawText(TextFormat("Rng %.0f", t.range()),   px + 90, py + 26, T.fs(13), T.textDim);
    DrawText(TextFormat("Rate %.1f/s", t.fireRate()), px + 8, py + 42, T.fs(13), T.textDim);
    if (!t.maxUpgrade())
        DrawText(TextFormat("LMB upgrade  $%d", t.upgradeCost()), px + 8, py + 58, T.fs(13), T.gold);
    else
        DrawText("MAX  (RMB sell)", px + 8, py + 58, T.fs(13), T.gold);
}

void Renderer::drawStatPanel(int x, int y, int w, const char* label,
                             const char* value, Color accent) const {
    const Theme& T = theme_;
    DrawRectangle(x, y, w, 52, T.panel);
    DrawRectangleLinesEx({(float)x, (float)y, (float)w, 52.f}, 1.f, T.panelEdge);
    DrawRectangle(x, y, 4, 52, accent);
    DrawText(label, x + 12, y + 7, T.fs(13), T.textDim);
    DrawText(value, x + 12, y + 24, T.fs(22), T.text);
}

void Renderer::drawHUD(const Economy& economy, const WaveManager& waves,
                       const std::vector<TowerType>& types,
                       int selectedTypeIdx, bool paused, float speed,
                       bool endless) const {
    const Theme& T = theme_;
    int hy = cfg_.screenH - cfg_.hudHeight;
    DrawRectangle(0, hy, cfg_.screenW, cfg_.hudHeight, T.bg);
    DrawLine(0, hy, cfg_.screenW, hy, T.panelEdge);

    int y = hy + 10;
    drawStatPanel(10,  y, 120, "MONEY", TextFormat("$%d", economy.money()), T.gold);
    drawStatPanel(138, y, 100, "LIVES", TextFormat("%d", economy.lives()),  T.danger);
    drawStatPanel(246, y, 120, "SCORE", TextFormat("%d", economy.score()),  T.accent);
    const char* waveStr = endless
        ? TextFormat("WAVE %d", waves.currentWave() + 1)
        : TextFormat("%d / %d", waves.currentWave() + 1, waves.totalWaves());
    drawStatPanel(374, y, 150, endless ? "ENDLESS" : "WAVE", waveStr, rgb(150, 110, 220));

    int bx = 540, by = hy + 12;
    for (int i = 0; i < (int)types.size(); ++i) {
        const auto& tt = types[i];
        bool sel = (i == selectedTypeIdx);
        bool afford = economy.canAfford(tt.baseCost);
        DrawRectangle(bx, by, 128, 60, sel ? rgb(70, 90, 130) : T.panel);
        DrawRectangleLinesEx({(float)bx, (float)by, 128.f, 60.f}, sel ? 2.f : 1.f,
                             sel ? WHITE : T.panelEdge);
        DrawCircle(bx + 18, by + 22, 10, rgb(tt.r, tt.g, tt.b));
        DrawCircleLines(bx + 18, by + 22, 10, BLACK);
        DrawText(TextFormat("%d", i + 1), bx + 6, by + 4, T.fs(12), T.textDim);
        DrawText(tt.name.c_str(), bx + 34, by + 12, T.fs(15), T.text);
        DrawText(TextFormat("$%d", tt.baseCost), bx + 34, by + 32,
                 T.fs(16), afford ? T.gold : T.danger);
        bx += 134;
    }

    if (paused) DrawText("PAUSED", cfg_.screenW / 2 - 40, hy + 6, T.fs(22), T.gold);
    const char* spd = speed < 1.5f ? "SPEED 1x" : speed < 3.f ? "SPEED 2x" : "SPEED 4x";
    DrawText(spd, cfg_.screenW - 110, hy + 8, T.fs(16), T.textDim);
    DrawText("LMB place/upgrade  RMB sell  1-4 select  P pause  SPACE 1x/2x/4x  R restart  M menu",
             10, cfg_.screenH - 18, T.fs(12), T.textDim);
}

void Renderer::drawOverlay(const std::string& title, const std::string& subtitle,
                           const std::string& instruction) const {
    const Theme& T = theme_;
    DrawRectangle(0, 0, cfg_.screenW, cfg_.screenH, {0, 0, 0, 170});
    int cx = cfg_.screenW / 2, cy = cfg_.screenH / 2;
    int tw = MeasureText(title.c_str(), T.fs(64));
    DrawText(title.c_str(), cx - tw / 2, cy - 80, T.fs(64), T.gold);
    if (!subtitle.empty()) {
        int sw = MeasureText(subtitle.c_str(), T.fs(26));
        DrawText(subtitle.c_str(), cx - sw / 2, cy + 4, T.fs(26), T.text);
    }
    int iw = MeasureText(instruction.c_str(), T.fs(20));
    DrawText(instruction.c_str(), cx - iw / 2, cy + 52, T.fs(20), T.textDim);
}

void Renderer::drawEndScreen(const std::string& title, const GameStats& s,
                             const std::string& instruction) const {
    const Theme& T = theme_;
    DrawRectangle(0, 0, cfg_.screenW, cfg_.screenH, {0, 0, 0, 180});
    int cx = cfg_.screenW / 2, cy = cfg_.screenH / 2;
    int tw = MeasureText(title.c_str(), T.fs(60));
    DrawText(title.c_str(), cx - tw / 2, cy - 170, T.fs(60), T.gold);

    int pw = 360, px = cx - pw / 2, py = cy - 80, rowH = 30;
    DrawRectangle(px, py, pw, rowH * 5 + 16, T.panel);
    DrawRectangleLinesEx({(float)px, (float)py, (float)pw, (float)(rowH * 5 + 16)}, 1.f, T.panelEdge);
    struct Row { const char* k; int v; };
    Row rows[] = {
        {"Waves survived", s.wavesSurvived},
        {"Enemies killed", s.enemiesKilled},
        {"Towers built",   s.towersBuilt},
        {"Damage dealt",   s.damageDealt},
        {"Money earned",   s.moneyEarned},
    };
    int ry = py + 12;
    for (auto& r : rows) {
        DrawText(r.k, px + 18, ry, T.fs(18), T.textDim);
        const char* val = TextFormat("%d", r.v);
        DrawText(val, px + pw - 18 - MeasureText(val, T.fs(18)), ry, T.fs(18), T.text);
        ry += rowH;
    }

    int iw = MeasureText(instruction.c_str(), T.fs(20));
    DrawText(instruction.c_str(), cx - iw / 2, cy + 130, T.fs(20), T.textDim);
}

void Renderer::drawFps() const {
    if (theme_.showFps) DrawFPS(cfg_.screenW - 90, 8);
}

} // namespace td
