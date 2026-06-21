#pragma once
#include <raylib.h>
#include "td/app/Theme.hpp"
#include <string>
#include <vector>

// A tiny immediate-mode UI toolkit: each call draws a control and returns
// whether it was activated this frame. No retained widget tree, no per-widget
// objects — state lives in the caller. Keeps the menu code declarative and the
// widgets fully reusable across screens.
namespace td::ui {

struct Context {
    Vector2      mouse{};
    bool         clicked{false};   // left button pressed this frame
    bool         down{false};      // left button held (for sliders)
    const Theme* theme{nullptr};
};

bool button(const Context& c, Rectangle r, const std::string& label, bool enabled = true);

// Boolean toggle (checkbox-style). Returns true if the value changed.
bool toggle(const Context& c, Rectangle r, const std::string& label, bool& value);

// Horizontal slider in [lo, hi]. Returns true if the value changed.
bool slider(const Context& c, Rectangle r, const std::string& label,
            float& value, float lo, float hi);

// Cycling selector ( < label: option > ). Returns true if the index changed.
bool selector(const Context& c, Rectangle r, const std::string& label,
              int& index, const std::vector<std::string>& options);

// Single-line text field. Captures typing every frame it is drawn (suitable for
// one focused field per screen). Returns true if the text changed.
bool textInput(const Context& c, Rectangle r, const std::string& label,
               std::string& value, int maxLen = 12);

void label(const Context& c, float x, float y, const std::string& text,
           int size, Color col);

void labelCentered(const Context& c, float cx, float y, const std::string& text,
                   int size, Color col);

} // namespace td::ui
