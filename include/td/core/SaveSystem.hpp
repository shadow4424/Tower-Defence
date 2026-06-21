#pragma once
#include "td/core/Settings.hpp"
#include <string>
#include <vector>

namespace td {

struct HighScore {
    std::string level;
    int         score{0};
    std::string date;
    std::string name{"Player"};
};

class SaveSystem {
public:
    explicit SaveSystem(const std::string& saveDir);

    void        saveSettings(const Settings& s);
    Settings    loadSettings();

    void                    addHighScore(const HighScore& hs);
    std::vector<HighScore>  loadHighScores(const std::string& level);

private:
    std::string saveDir_;
    std::string settingsPath() const;
    std::string scoresPath()   const;
};

} // namespace td
