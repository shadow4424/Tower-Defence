#include "td/app/Menu.hpp"
#include "td/core/Difficulty.hpp"
#include <raylib.h>

namespace td {

Menu::Menu(Settings& settings, SaveSystem& save,
           std::vector<std::string> levelNames,
           std::vector<std::string> levelKeys)
    : settings_(settings), save_(save),
      levelNames_(std::move(levelNames)), levelKeys_(std::move(levelKeys)),
      pendingName_(settings.playerName) {}

MenuResult Menu::run(const ui::Context& c, int w, int h) {
    const Theme& T = *c.theme;
    ClearBackground(T.bg);
    ui::labelCentered(c, w / 2.f, h * 0.06f, "TOWER  DEFENCE", 52, T.gold);
    if (T.showFps) DrawFPS(10, 10);

    switch (screen_) {
        case MenuScreen::Main:          return drawMain(c, w, h);
        case MenuScreen::LevelSelect:   return drawLevelSelect(c, w, h);
        case MenuScreen::NameEntry:     return drawNameEntry(c, w, h);
        case MenuScreen::Leaderboard:   drawLeaderboard(c, w, h);   break;
        case MenuScreen::Settings:      drawSettings(c, w, h);      break;
        case MenuScreen::Accessibility: drawAccessibility(c, w, h); break;
    }
    return {};
}

MenuResult Menu::drawMain(const ui::Context& c, int w, int h) {
    float bw = 320, bh = 54, x = w / 2.f - bw / 2.f, y = h * 0.24f, gap = 12;
    if (ui::button(c, {x, y, bw, bh}, "Play"))          screen_ = MenuScreen::LevelSelect;
    y += bh + gap;
    if (ui::button(c, {x, y, bw, bh}, "Endless Mode")) {
        pendingLevel_ = -1;
        pendingName_  = settings_.playerName;
        screen_ = MenuScreen::NameEntry;
    }
    y += bh + gap;
    if (ui::button(c, {x, y, bw, bh}, "Leaderboard"))   screen_ = MenuScreen::Leaderboard;
    y += bh + gap;
    if (ui::button(c, {x, y, bw, bh}, "Settings"))      screen_ = MenuScreen::Settings;
    y += bh + gap;
    if (ui::button(c, {x, y, bw, bh}, "Accessibility")) screen_ = MenuScreen::Accessibility;
    y += bh + gap;
    if (ui::button(c, {x, y, bw, bh}, "Quit"))
        return {MenuAction::Quit};

    ui::labelCentered(c, w / 2.f, h - 32,
        std::string("Difficulty: ") + difficultyParams(settings_.difficulty).name,
        16, c.theme->textDim);
    return {};
}

MenuResult Menu::drawLevelSelect(const ui::Context& c, int w, int h) {
    ui::labelCentered(c, w / 2.f, h * 0.19f, "Select Level", 28, c.theme->text);
    float bw = 360, bh = 58, x = w / 2.f - bw / 2.f, y = h * 0.28f, gap = 12;
    for (int i = 0; i < (int)levelNames_.size(); ++i) {
        if (ui::button(c, {x, y, bw, bh}, levelNames_[i])) {
            pendingLevel_ = i;
            pendingName_  = settings_.playerName;
            screen_ = MenuScreen::NameEntry;
        }
        y += bh + gap;
    }
    y += 10;
    if (ui::button(c, {x, y, bw, 52}, "Back")) screen_ = MenuScreen::Main;
    return {};
}

MenuResult Menu::drawNameEntry(const ui::Context& c, int w, int h) {
    const Theme& T = *c.theme;
    bool isEndless = (pendingLevel_ < 0);
    std::string modeLabel = isEndless ? "Endless Mode"
                          : levelNames_[pendingLevel_];
    ui::labelCentered(c, w / 2.f, h * 0.20f,
                      "Starting: " + modeLabel, 26, T.text);

    float pw = 520, x = w / 2.f - pw / 2.f, y = h * 0.32f;

    // Name field — always active (one field per screen, no focus needed)
    ui::textInput(c, {x, y, pw, 58}, "Your Name", pendingName_, 12);
    y += 78;

    // Difficulty picker
    int diff = (int)settings_.difficulty;
    if (ui::selector(c, {x, y, pw, 52}, "Difficulty", diff, {"Easy", "Normal", "Hard"}))
        settings_.difficulty = (Difficulty)diff;
    y += 70;

    if (ui::button(c, {x, y, pw * 0.55f, 56}, "Start!")) {
        // Trim whitespace; fall back to "Player" if empty
        std::string name = pendingName_;
        while (!name.empty() && name.front() == ' ') name.erase(name.begin());
        while (!name.empty() && name.back()  == ' ') name.pop_back();
        if (name.empty()) name = "Player";
        settings_.playerName = name;
        persist();
        MenuResult r;
        r.action      = isEndless ? MenuAction::StartEndless : MenuAction::StartLevel;
        r.levelIndex  = pendingLevel_;
        r.playerName  = name;
        return r;
    }
    if (ui::button(c, {x + pw * 0.6f, y, pw * 0.4f, 56}, "Back"))
        screen_ = isEndless ? MenuScreen::Main : MenuScreen::LevelSelect;
    return {};
}

void Menu::drawLeaderboard(const ui::Context& c, int w, int h) {
    const Theme& T = *c.theme;
    ui::labelCentered(c, w / 2.f, h * 0.17f, "Leaderboard", 28, T.text);

    // Level tabs: levels + Endless
    std::vector<std::string> tabs = levelNames_;
    tabs.push_back("Endless");
    std::vector<std::string> keys = levelKeys_;
    keys.push_back("endless");

    float tw = 120, tx = w / 2.f - (tabs.size() * (tw + 6)) / 2.f, ty = h * 0.25f;
    for (int i = 0; i < (int)tabs.size(); ++i) {
        bool sel = (lbLevel_ == i);
        DrawRectangle((int)tx, (int)ty, (int)tw, 36,
                      sel ? T.accent : T.panel);
        DrawRectangleLinesEx({tx, ty, tw, 36}, sel ? 2.f : 1.f,
                             sel ? WHITE : T.panelEdge);
        ui::labelCentered(c, tx + tw / 2.f, ty + 8, tabs[i], 16, sel ? T.bg : T.text);
        if (CheckCollisionPointRec(c.mouse, {tx, ty, tw, 36}) && c.clicked)
            lbLevel_ = i;
        tx += tw + 6;
    }

    float py = h * 0.34f, pw = 540, px = w / 2.f - pw / 2.f;
    DrawRectangle((int)px, (int)py, (int)pw, 300, T.panel);
    DrawRectangleLinesEx({px, py, pw, 300}, 1.f, T.panelEdge);
    ui::label(c, px + 22, py + 12, "RANK",  15, T.textDim);
    ui::label(c, px + 120, py + 12, "NAME", 15, T.textDim);
    ui::label(c, px + pw - 120, py + 12, "SCORE", 15, T.textDim);

    auto scores = save_.loadHighScores(lbLevel_ < (int)keys.size() ? keys[lbLevel_] : "");
    if (scores.empty()) {
        ui::labelCentered(c, px + pw / 2.f, py + 148, "No scores yet!", 20, T.textDim);
    } else {
        float ry = py + 46;
        for (int i = 0; i < (int)scores.size() && i < 10; ++i) {
            Color rc = i == 0 ? T.gold : T.text;
            ui::label(c, px + 26,   ry, "#" + std::to_string(i + 1), 18, rc);
            ui::label(c, px + 120,  ry, scores[i].name, 18, rc);
            ui::label(c, px + pw - 120, ry, std::to_string(scores[i].score), 18, rc);
            ry += 26;
        }
    }

    if (ui::button(c, {w / 2.f - 160, h - 80.f, 320, 52}, "Back"))
        screen_ = MenuScreen::Main;
}

void Menu::drawSettings(const ui::Context& c, int w, int h) {
    ui::labelCentered(c, w / 2.f, h * 0.18f, "Settings", 28, c.theme->text);
    float pw = 560, x = w / 2.f - pw / 2.f, y = h * 0.28f;

    ui::slider(c, {x, y, pw, 56}, "Master Volume", settings_.masterVolume, 0.f, 1.f);
    y += 70;
    ui::toggle(c, {x, y, pw, 52}, "Mute Audio", settings_.muted);
    y += 80;

    if (ui::button(c, {w / 2.f - 160, h - 90.f, 320, 52}, "Back")) {
        persist();
        screen_ = MenuScreen::Main;
    }
}

void Menu::drawAccessibility(const ui::Context& c, int w, int h) {
    ui::labelCentered(c, w / 2.f, h * 0.15f, "Accessibility", 28, c.theme->text);
    ui::labelCentered(c, w / 2.f, h * 0.15f + 34,
        "Colour-blind modes add letter markers so colour is never the only cue",
        14, c.theme->textDim);
    float pw = 600, x = w / 2.f - pw / 2.f, y = h * 0.26f;

    int cb = (int)settings_.colorBlind;
    if (ui::selector(c, {x, y, pw, 50}, "Colour-Blind Mode", cb,
                     {"Off", "Protanopia", "Deuteranopia", "Tritanopia"}))
        settings_.colorBlind = (ColorBlindMode)cb;
    y += 60;

    ui::toggle(c, {x, y, pw, 48}, "High Contrast",    settings_.highContrast);   y += 56;
    ui::toggle(c, {x, y, pw, 48}, "Reduced Motion",   settings_.reducedMotion);  y += 56;
    ui::toggle(c, {x, y, pw, 48}, "Show FPS",         settings_.showFps);        y += 56;
    ui::slider(c, {x, y, pw, 56}, "UI Scale",         settings_.uiScale, 0.8f, 1.5f);

    if (ui::button(c, {w / 2.f - 160, h - 80.f, 320, 52}, "Back")) {
        persist();
        screen_ = MenuScreen::Main;
    }
}

} // namespace td
