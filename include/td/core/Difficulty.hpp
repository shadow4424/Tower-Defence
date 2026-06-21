#pragma once
#include "td/core/Settings.hpp"

namespace td {

// Tunable parameters that each difficulty applies to a run. Keeping these in
// one data table makes balancing a single-file change.
struct DifficultyParams {
    int         startMoney;
    int         startLives;
    float       healthScale;   // per-wave enemy health multiplier base
    const char* name;
};

DifficultyParams difficultyParams(Difficulty d);

} // namespace td
