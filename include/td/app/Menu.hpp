#pragma once
#include "td/core/Settings.hpp"
#include "td/core/SaveSystem.hpp"
#include "td/app/Widgets.hpp"
#include <string>
#include <vector>

namespace td {

enum class MenuScreen { Main, LevelSelect, NameEntry, Leaderboard, Settings, Accessibility };
enum class MenuAction { None, StartLevel, StartEndless, Quit };

struct MenuResult {
    MenuAction  action{MenuAction::None};
    int         levelIndex{-1};
    std::string playerName;
};

class Menu {
public:
    Menu(Settings& settings, SaveSystem& save,
         std::vector<std::string> levelNames,
         std::vector<std::string> levelKeys);

    MenuResult run(const ui::Context& c, int screenW, int screenH);
    void reset() { screen_ = MenuScreen::Main; }

private:
    Settings&                settings_;
    SaveSystem&              save_;
    std::vector<std::string> levelNames_;
    std::vector<std::string> levelKeys_;
    MenuScreen               screen_{MenuScreen::Main};
    int                      lbLevel_{0};
    // NameEntry state
    int                      pendingLevel_{-1};   // -1 = endless
    std::string              pendingName_{"Player"};

    MenuResult drawMain(const ui::Context& c, int w, int h);
    MenuResult drawLevelSelect(const ui::Context& c, int w, int h);
    MenuResult drawNameEntry(const ui::Context& c, int w, int h);
    void       drawLeaderboard(const ui::Context& c, int w, int h);
    void       drawSettings(const ui::Context& c, int w, int h);
    void       drawAccessibility(const ui::Context& c, int w, int h);

    void persist() { save_.saveSettings(settings_); }
};

} // namespace td
