#include "td/app/Game.hpp"
#include "td/core/Difficulty.hpp"
#include <raylib.h>
#include <filesystem>
#include <stdexcept>
#include <algorithm>

namespace td {
namespace fs = std::filesystem;

// ── construction ─────────────────────────────────────────────────────────────
Game::Game()
    : audio_(res_),
      renderer_(RenderConfig{kScreenW, kScreenH, 96}, res_),
      save_((fs::temp_directory_path() / "td_save").string())
{
    InitWindow(kScreenW, kScreenH, "Tower Defence");
    InitAudioDevice();
    SetTargetFPS(60);

    try {
        towerTypes_ = ConfigLoader::loadTowerTypes(ConfigLoader::resolveAssetPath("config/towers.json"));
        enemyTypes_ = ConfigLoader::loadEnemyTypes(ConfigLoader::resolveAssetPath("config/enemies.json"));
    } catch (const std::exception& ex) {
        TraceLog(LOG_WARNING, "Config load failed: %s", ex.what());
    }

    for (int i = 1; i <= 3; ++i) {
        std::string p = ConfigLoader::resolveAssetPath("maps/level" + std::to_string(i) + ".json");
        levelFiles_.push_back(p);   // keep even if missing; startLevel handles gracefully
        levelNames_.push_back("Level " + std::to_string(i));
    }

    settings_      = save_.loadSettings();
    theme_         = Theme::fromSettings(settings_);
    currentPlayer_ = settings_.playerName;
    audio_.applySettings(settings_);
    renderer_.setTheme(theme_);

    menu_ = std::make_unique<Menu>(settings_, save_, levelNames_, levelFiles_);
}

Game::~Game() { CloseAudioDevice(); CloseWindow(); }

// ── main loop ────────────────────────────────────────────────────────────────
void Game::run() {
    while (!WindowShouldClose() && !quit_) {
        theme_ = Theme::fromSettings(settings_);
        renderer_.setTheme(theme_);
        if (state_ == GameState::Menu) audio_.applySettings(settings_);

        float rawDt  = GetFrameTime();
        float gameDt = rawDt * gameSpeed_;

        handleInput();
        if (state_ == GameState::Playing) updateGame(gameDt);
        render();
    }
    save_.saveSettings(settings_);
}

// ── level lifecycle ───────────────────────────────────────────────────────────
void Game::startLevel(int idx, const std::string& playerName) {
    idx = std::clamp(idx, 0, (int)levelFiles_.size() - 1);
    DifficultyParams dp = difficultyParams(settings_.difficulty);
    isEndless_     = false;
    levelIdx_      = idx;
    currentPlayer_ = playerName;

    try {
        Map  map   = Map::loadFromFile(levelFiles_[idx]);
        auto waves = ConfigLoader::loadWaves(levelFiles_[idx]);
        world_ = std::make_unique<World>(std::move(map), std::move(waves),
                                          enemyTypes_, towerTypes_,
                                          dp.startMoney, dp.startLives,
                                          dp.healthScale, 1.f, false);
    } catch (const std::exception& ex) {
        TraceLog(LOG_ERROR, "Level load failed: %s", ex.what());
        returnToMenu(); return;
    }
    world_->start();
    state_             = GameState::Playing;
    selectedTowerType_ = 0;
    hoveredTowerIdx_   = -1;
    gameSpeed_         = 1.f;
}

void Game::startEndless(const std::string& playerName) {
    DifficultyParams dp = difficultyParams(settings_.difficulty);
    isEndless_     = true;
    levelIdx_      = 0;
    currentPlayer_ = playerName;

    // Endless uses the first level's map but with endless WaveManager.
    std::string mapPath = !levelFiles_.empty() ? levelFiles_[0] : "";
    try {
        Map map = mapPath.empty() || !fs::exists(mapPath)
                ? buildFallbackMap()
                : Map::loadFromFile(mapPath);
        // Seed with a few starter waves from level1; endless generates the rest.
        std::vector<WaveDef> startWaves;
        if (!mapPath.empty() && fs::exists(mapPath)) {
            try { startWaves = ConfigLoader::loadWaves(mapPath); } catch (...) {}
        }
        world_ = std::make_unique<World>(std::move(map), std::move(startWaves),
                                          enemyTypes_, towerTypes_,
                                          dp.startMoney, dp.startLives,
                                          dp.healthScale, 1.f, true);
    } catch (const std::exception& ex) {
        TraceLog(LOG_ERROR, "Endless start failed: %s", ex.what());
        returnToMenu(); return;
    }
    world_->start();
    state_             = GameState::Playing;
    selectedTowerType_ = 0;
    hoveredTowerIdx_   = -1;
    gameSpeed_         = 1.f;
}

void Game::recordScore() {
    if (!world_) return;
    std::string key = isEndless_ ? "endless"
                    : (levelIdx_ < (int)levelFiles_.size() ? levelFiles_[levelIdx_] : "");
    if (key.empty()) return;
    save_.addHighScore({key, world_->economy().score(), "", currentPlayer_});
}

void Game::returnToMenu() {
    state_ = GameState::Menu;
    world_.reset();
    menu_->reset();
}

// ── input ────────────────────────────────────────────────────────────────────
void Game::handleInput() {
    if (state_ == GameState::Menu) return;

    if (state_ == GameState::Win || state_ == GameState::GameOver) {
        if (IsKeyPressed(KEY_R))      { isEndless_ ? startEndless(currentPlayer_) : startLevel(levelIdx_, currentPlayer_); return; }
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_M)) { returnToMenu(); return; }
        return;
    }

    if (IsKeyPressed(KEY_M)) { returnToMenu(); return; }

    hoveredTowerIdx_ = -1;
    if (world_) { Vector2 mp = GetMousePosition(); hoveredTowerIdx_ = hoveredTowerAt({mp.x, mp.y}); }

    auto ir = input_.poll(world_ ? world_->map().tileSize : 64.f, hoveredTowerIdx_);
    switch (ir.intent) {
        case InputIntent::TogglePause:
            state_ = (state_ == GameState::Paused) ? GameState::Playing : GameState::Paused;
            audio_.playUI();
            break;
        case InputIntent::ToggleSpeed:
            // Cycle 1 → 2 → 4 → 1
            gameSpeed_ = gameSpeed_ < 1.5f ? 2.f : gameSpeed_ < 3.f ? 4.f : 1.f;
            break;
        case InputIntent::RestartGame:
            isEndless_ ? startEndless(currentPlayer_) : startLevel(levelIdx_, currentPlayer_);
            break;
        case InputIntent::SelectTowerType:
            if (ir.typeIndex >= 0 && ir.typeIndex < (int)towerTypes_.size()) {
                selectedTowerType_ = ir.typeIndex;
                audio_.playUI();
            }
            break;
        case InputIntent::PlaceTower:
            if (state_ == GameState::Playing) onPlaceTower(ir.col, ir.row);
            break;
        case InputIntent::UpgradeTower:
            if (state_ == GameState::Playing) onUpgradeTower(ir.towerIndex);
            break;
        case InputIntent::SellTower:
            if (state_ == GameState::Playing) onSellTower(ir.towerIndex);
            break;
        default: break;
    }
}

// ── update ────────────────────────────────────────────────────────────────────
void Game::updateGame(float dt) {
    if (!world_ || state_ != GameState::Playing) return;
    world_->update(dt);
    if (world_->result() == GameResult::Win) {
        recordScore();
        state_ = GameState::Win;
        audio_.playWin();
    } else if (world_->result() == GameResult::Lose) {
        recordScore();
        state_ = GameState::GameOver;
        audio_.playGameOver();
    }
}

// ── render ───────────────────────────────────────────────────────────────────
void Game::render() {
    BeginDrawing();
    ClearBackground(theme_.bg);

    if (state_ == GameState::Menu) {
        ui::Context ctx{ GetMousePosition(),
                         IsMouseButtonPressed(MOUSE_LEFT_BUTTON),
                         IsMouseButtonDown(MOUSE_LEFT_BUTTON),
                         &theme_ };
        MenuResult r = menu_->run(ctx, kScreenW, kScreenH);
        EndDrawing();
        if      (r.action == MenuAction::StartLevel)   { startLevel(r.levelIndex, r.playerName);   audio_.playUI(); }
        else if (r.action == MenuAction::StartEndless) { startEndless(r.playerName);                audio_.playUI(); }
        else if (r.action == MenuAction::Quit)         { quit_ = true; }
        return;
    }

    if (world_) {
        renderer_.drawMap(world_->map());
        renderer_.drawEnemies(world_->enemies());
        renderer_.drawTowers(world_->towers(), hoveredTowerIdx_);
        renderer_.drawProjectiles(world_->projectiles());

        Vector2 mp = GetMousePosition();
        bool overTower = hoveredTowerIdx_ >= 0 && hoveredTowerIdx_ < (int)world_->towers().size();
        if (overTower)
            renderer_.drawTowerInfo(world_->towers()[hoveredTowerIdx_]);
        else if (selectedTowerType_ >= 0 && selectedTowerType_ < (int)towerTypes_.size())
            renderer_.drawPlacementGhost({mp.x, mp.y}, world_->map(),
                                         towerTypes_[selectedTowerType_], world_->economy());

        renderer_.drawHUD(world_->economy(), world_->waves(),
                          world_->towerTypes(), selectedTowerType_,
                          state_ == GameState::Paused, gameSpeed_, isEndless_);
    }

    if (state_ == GameState::Win) {
        std::string title = isEndless_ ? "ENDLESS OVER" : "LEVEL CLEAR!";
        renderer_.drawEndScreen(title, world_->stats(),
                                "R replay   M menu");
    }
    if (state_ == GameState::GameOver)
        renderer_.drawEndScreen("GAME OVER", world_->stats(), "R retry   M menu");
    if (state_ == GameState::Paused)
        renderer_.drawOverlay("PAUSED", "", "P or ESC to resume");

    renderer_.drawFps();
    EndDrawing();
}

// ── helpers ───────────────────────────────────────────────────────────────────
void Game::onPlaceTower(int col, int row) {
    if (!world_ || towerTypes_.empty()) return;
    if (world_->placeTower(col, row, towerTypes_[selectedTowerType_].id))
        audio_.playUI();
}
void Game::onUpgradeTower(int idx) { if (world_ && world_->upgradeTower(idx)) audio_.playUI(); }
void Game::onSellTower(int idx)    { if (world_ && world_->sellTower(idx))    audio_.playUI(); }

int Game::hoveredTowerAt(Vec2 worldPos) const {
    if (!world_) return -1;
    const auto& towers = world_->towers();
    for (int i = 0; i < (int)towers.size(); ++i) {
        if (Vec2::distance(worldPos, towers[i].position()) <= towers[i].type().radius + 4.f)
            return i;
    }
    return -1;
}

// Minimal fallback map for endless when no level files exist
Map Game::buildFallbackMap() const {
    return Map::loadFromString(R"({
        "tileSize": 64,
        "grid": [
            "S###################",
            ".###################",
            ".###################",
            ".##################.",
            ".##################.",
            ".##################.",
            ".##################G",
            "....................",
            "...................."
        ],
        "waypoints": [[0,0],[19,0],[19,6]]
    })");
}

} // namespace td
