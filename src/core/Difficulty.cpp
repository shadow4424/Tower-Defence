#include "td/core/Difficulty.hpp"

namespace td {

DifficultyParams difficultyParams(Difficulty d) {
    switch (d) {
        case Difficulty::Easy:   return {300, 25, 1.10f, "Easy"};
        case Difficulty::Hard:   return {150, 12, 1.22f, "Hard"};
        case Difficulty::Normal:
        default:                 return {200, 20, 1.15f, "Normal"};
    }
}

} // namespace td
