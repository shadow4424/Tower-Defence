#pragma once
#include <raylib.h>
#include "td/core/Settings.hpp"

namespace td {

// Resolved visual theme derived from user Settings. Centralises every colour and
// accessibility flag so both the Renderer and the UI widgets stay consistent and
// honour colour-blind / high-contrast / scaling preferences.
struct Theme {
    Color bg, panel, panelEdge, grass, grassAlt, path, pathEdge, blocked, spawn, goal;
    Color gold, textDim, text, accent, danger, good;

    bool  reducedMotion{false};
    bool  highContrast{false};
    bool  enemyMarkers{false};   // redundant letter coding so colour isn't the only cue
    bool  showFps{false};
    float uiScale{1.f};

    // Font size scaled by the accessibility UI-scale preference.
    int fs(int base) const {
        int v = static_cast<int>(base * uiScale);
        return v < 8 ? 8 : v;
    }

    static Theme fromSettings(const Settings& s);
};

} // namespace td
