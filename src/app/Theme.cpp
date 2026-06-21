#include "td/app/Theme.hpp"

namespace td {

Theme Theme::fromSettings(const Settings& s) {
    Theme t;
    // ── default palette ──────────────────────────────────────────────────────
    t.bg        = {18, 20, 28, 255};
    t.panel     = {26, 28, 40, 235};
    t.panelEdge = {60, 64, 86, 255};
    t.grass     = {46, 110, 58, 255};
    t.grassAlt  = {52, 122, 64, 255};
    t.path      = {196, 168, 124, 255};
    t.pathEdge  = {168, 142, 102, 255};
    t.blocked   = {70, 72, 84, 255};
    t.spawn     = {230, 150, 50, 255};
    t.goal      = {206, 60, 78, 255};
    t.gold      = {255, 205, 80, 255};
    t.textDim   = {150, 156, 176, 255};
    t.text      = {235, 238, 245, 255};
    t.accent    = {90, 170, 230, 255};
    t.danger    = {220, 70, 60, 255};
    t.good      = {70, 200, 90, 255};

    // ── colour-blind-safe palettes (Okabe–Ito inspired) ─────────────────────
    // The grass-green / goal-red pairing is the classic problem combo, so we
    // recolour the terrain into hues that stay distinct under each deficiency.
    switch (s.colorBlind) {
        case ColorBlindMode::Protanopia:
        case ColorBlindMode::Deuteranopia:
            t.grass    = {0, 114, 178, 255};     // blue
            t.grassAlt = {12, 130, 196, 255};
            t.path     = {200, 196, 184, 255};
            t.goal     = {213, 94, 0, 255};      // vermillion
            t.spawn    = {204, 121, 167, 255};   // reddish-purple
            t.accent   = {86, 180, 233, 255};
            break;
        case ColorBlindMode::Tritanopia:
            t.grass    = {0, 158, 115, 255};     // bluish-green
            t.grassAlt = {16, 170, 128, 255};
            t.goal     = {204, 0, 80, 255};      // magenta
            t.spawn    = {213, 94, 0, 255};
            t.accent   = {0, 158, 115, 255};
            break;
        case ColorBlindMode::None:
        default: break;
    }

    // ── high contrast ────────────────────────────────────────────────────────
    if (s.highContrast) {
        t.bg        = {6, 6, 8, 255};
        t.panel     = {0, 0, 0, 245};
        t.panelEdge = {220, 224, 235, 255};
        t.text      = {255, 255, 255, 255};
        t.textDim   = {210, 214, 224, 255};
        t.pathEdge  = {255, 255, 255, 255};
        t.grass     = {24, 60, 32, 255};
        t.grassAlt  = {30, 72, 40, 255};
    }

    t.reducedMotion = s.reducedMotion;
    t.highContrast  = s.highContrast;
    t.showFps       = s.showFps;
    t.uiScale       = s.uiScale;
    t.enemyMarkers  = (s.colorBlind != ColorBlindMode::None) || s.highContrast;
    return t;
}

} // namespace td
