#include "td/core/SaveSystem.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace td {

using json = nlohmann::json;
namespace fs = std::filesystem;

SaveSystem::SaveSystem(const std::string& saveDir) : saveDir_(saveDir) {
    fs::create_directories(saveDir_);
}

std::string SaveSystem::settingsPath() const { return saveDir_ + "/settings.json"; }
std::string SaveSystem::scoresPath()   const { return saveDir_ + "/scores.json"; }

void SaveSystem::saveSettings(const Settings& s) {
    json j;
    j["masterVolume"]  = s.masterVolume;
    j["muted"]         = s.muted;
    j["difficulty"]    = static_cast<int>(s.difficulty);
    j["lastLevel"]     = s.lastLevel;
    j["playerName"]    = s.playerName;
    j["colorBlind"]    = static_cast<int>(s.colorBlind);
    j["highContrast"]  = s.highContrast;
    j["reducedMotion"] = s.reducedMotion;
    j["showFps"]       = s.showFps;
    j["uiScale"]       = s.uiScale;
    std::ofstream(settingsPath()) << j.dump(2);
}

Settings SaveSystem::loadSettings() {
    std::ifstream f(settingsPath());
    if (!f) return {};
    json j = json::parse(f, nullptr, false);
    if (j.is_discarded()) return {};
    Settings s;
    s.masterVolume  = j.value("masterVolume", 1.f);
    s.muted         = j.value("muted", false);
    s.difficulty    = static_cast<Difficulty>(j.value("difficulty", 1));
    s.lastLevel     = j.value("lastLevel", 0);
    s.playerName    = j.value("playerName", std::string("Player"));
    s.colorBlind    = static_cast<ColorBlindMode>(j.value("colorBlind", 0));
    s.highContrast  = j.value("highContrast", false);
    s.reducedMotion = j.value("reducedMotion", false);
    s.showFps       = j.value("showFps", false);
    s.uiScale       = j.value("uiScale", 1.0f);
    return s;
}

void SaveSystem::addHighScore(const HighScore& hs) {
    auto scores = loadHighScores(hs.level);
    scores.push_back(hs);
    // Keep top 10 per level; sort descending by score
    std::sort(scores.begin(), scores.end(),
              [](const HighScore& a, const HighScore& b){ return a.score > b.score; });
    if (scores.size() > 10) scores.resize(10);

    // Load full file, merge this level's scores, save
    json all;
    std::ifstream f(scoresPath());
    if (f) { all = json::parse(f, nullptr, false); }
    if (all.is_discarded() || !all.is_object()) all = json::object();

    json arr = json::array();
    for (const auto& sc : scores)
        arr.push_back({{"score", sc.score}, {"date", sc.date}, {"name", sc.name}});
    all[hs.level] = arr;
    std::ofstream(scoresPath()) << all.dump(2);
}

std::vector<HighScore> SaveSystem::loadHighScores(const std::string& level) {
    std::ifstream f(scoresPath());
    if (!f) return {};
    json all = json::parse(f, nullptr, false);
    if (all.is_discarded() || !all.contains(level)) return {};
    std::vector<HighScore> out;
    for (const auto& item : all[level])
        out.push_back({level, item.value("score", 0), item.value("date", ""),
                       item.value("name", std::string("Player"))});
    return out;
}

} // namespace td
