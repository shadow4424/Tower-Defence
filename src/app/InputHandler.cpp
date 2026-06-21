#include "td/app/InputHandler.hpp"
#include <raylib.h>

namespace td {

/// Polls all raw input sources and returns at most one intent per frame.
/// Priority order: keyboard shortcuts → mouse clicks. The first match wins
/// so a simultaneous keypress and click never produces two intents.
InputResult InputHandler::poll(float tileSize, int hoveredTowerIdx) {
    InputResult r;
    Vector2 mp = GetMousePosition();
    r.mouseWorld = {mp.x, mp.y};

    // Number keys 1-4: select tower type
    for (int i = 0; i < 4; ++i) {
        if (IsKeyPressed(KEY_ONE + i)) {
            r.intent    = InputIntent::SelectTowerType;
            r.typeIndex = i;
            return r;
        }
    }

    // Pause: P or Escape
    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
        r.intent = InputIntent::TogglePause;
        return r;
    }

    // Speed toggle: Space
    if (IsKeyPressed(KEY_SPACE)) {
        r.intent = InputIntent::ToggleSpeed;
        return r;
    }

    // Restart: R
    if (IsKeyPressed(KEY_R)) {
        r.intent = InputIntent::RestartGame;
        return r;
    }

    // Next level: N
    if (IsKeyPressed(KEY_N)) {
        r.intent = InputIntent::NextLevel;
        return r;
    }

    // Left click: upgrade existing tower or place new one
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (hoveredTowerIdx >= 0) {
            r.intent      = InputIntent::UpgradeTower;
            r.towerIndex  = hoveredTowerIdx;
        } else {
            r.col    = static_cast<int>(mp.x / tileSize);
            r.row    = static_cast<int>(mp.y / tileSize);
            r.intent = InputIntent::PlaceTower;
        }
        return r;
    }

    // Right click on tower: sell
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) && hoveredTowerIdx >= 0) {
        r.intent     = InputIntent::SellTower;
        r.towerIndex = hoveredTowerIdx;
        return r;
    }

    return r;
}

} // namespace td
