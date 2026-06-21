#pragma once
#include "td/core/Vec2.hpp"
#include <string>
#include <optional>

namespace td {

/// High-level action the player performed this frame.
/// The game loop maps these intents to state changes rather than reacting to
/// raw keys/buttons directly, keeping input logic out of game logic.
enum class InputIntent {
    None,
    PlaceTower,       // left-click on an empty buildable cell
    SellTower,        // right-click on an existing tower
    UpgradeTower,     // left-click on an existing tower
    SelectTowerType,  // number keys 1-4; typeIndex indicates which
    TogglePause,      // P or Escape
    ToggleSpeed,      // Space
    RestartGame,      // R
    GoToMenu,
    ConfirmMenu,
    NextLevel,        // N
};

/// Result of a single call to InputHandler::poll().
/// Fields beyond intent are only meaningful for the relevant intents.
struct InputResult {
    InputIntent intent{InputIntent::None};
    int   col{-1}, row{-1};    // grid cell for PlaceTower
    int   towerIndex{-1};      // index into towers array for Sell/Upgrade
    int   typeIndex{-1};       // tower type selection index for SelectTowerType
    Vec2  mouseWorld{};
};

/// Reads raw raylib input each frame and returns a single interpreted intent.
/// Returns at most one intent per call; callers should invoke once per game tick.
class InputHandler {
public:
    /// @param tileSize   pixel size of one grid tile (used to convert mouse pos to grid coords)
    /// @param hoveredTowerIdx  index of the tower under the cursor, or -1 if none
    InputResult poll(float tileSize, int hoveredTowerIdx);
};

} // namespace td
