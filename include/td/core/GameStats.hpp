#pragma once

namespace td {

// Per-run telemetry, surfaced on the end screen and usable for analytics.
struct GameStats {
    int enemiesKilled{0};
    int towersBuilt{0};
    int damageDealt{0};
    int moneyEarned{0};
    int wavesSurvived{0};
};

} // namespace td
