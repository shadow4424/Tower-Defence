#pragma once
#include <string>

namespace td {

enum class Difficulty { Easy, Normal, Hard };

// Colour-vision deficiency presets. Drives a colour-blind-safe palette plus
// redundant shape/letter coding on enemies (so colour is never the only cue).
enum class ColorBlindMode { None, Protanopia, Deuteranopia, Tritanopia };

// Persisted user settings (audio + gameplay + accessibility).
struct Settings {
    // Audio
    float          masterVolume{1.f};
    bool           muted{false};
    // Gameplay
    Difficulty     difficulty{Difficulty::Normal};
    int            lastLevel{0};
    std::string    playerName{"Player"};   // shown on the leaderboard
    // Accessibility
    ColorBlindMode colorBlind{ColorBlindMode::None};
    bool           highContrast{false};
    bool           reducedMotion{false};
    bool           showFps{false};
    float          uiScale{1.0f};        // 0.8 .. 1.5
};

} // namespace td
