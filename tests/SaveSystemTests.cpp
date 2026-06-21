#include <gtest/gtest.h>
#include "td/core/SaveSystem.hpp"
#include <filesystem>

using namespace td;
namespace fs = std::filesystem;

static std::string tmpDir() {
    auto d = fs::temp_directory_path() / ("td_test_" + std::to_string(::testing::UnitTest::GetInstance()->random_seed()));
    fs::create_directories(d);
    return d.string();
}

TEST(SaveSystem, SettingsRoundTrip) {
    auto dir = tmpDir();
    Settings s;
    s.masterVolume  = 0.4f;
    s.muted         = true;
    s.difficulty    = Difficulty::Hard;
    s.lastLevel     = 2;
    s.colorBlind    = ColorBlindMode::Deuteranopia;
    s.highContrast  = true;
    s.reducedMotion = true;
    s.showFps       = true;
    s.uiScale       = 1.25f;
    s.playerName    = "Ada";

    { SaveSystem ss(dir); ss.saveSettings(s); }

    SaveSystem ss2(dir);
    Settings loaded = ss2.loadSettings();
    EXPECT_FLOAT_EQ(loaded.masterVolume, 0.4f);
    EXPECT_TRUE(loaded.muted);
    EXPECT_EQ(loaded.difficulty, Difficulty::Hard);
    EXPECT_EQ(loaded.lastLevel, 2);
    EXPECT_EQ(loaded.colorBlind, ColorBlindMode::Deuteranopia);
    EXPECT_TRUE(loaded.highContrast);
    EXPECT_TRUE(loaded.reducedMotion);
    EXPECT_TRUE(loaded.showFps);
    EXPECT_FLOAT_EQ(loaded.uiScale, 1.25f);
    EXPECT_EQ(loaded.playerName, "Ada");

    fs::remove_all(dir);
}

TEST(SaveSystem, DefaultsWhenMissing) {
    auto dir = (fs::temp_directory_path() / "td_test_missing_xyz").string();
    fs::remove_all(dir);
    SaveSystem ss(dir);
    Settings s = ss.loadSettings();
    EXPECT_EQ(s.difficulty, Difficulty::Normal);   // default = 1
    EXPECT_FALSE(s.highContrast);
    fs::remove_all(dir);
}

TEST(SaveSystem, HighScoreSortedAndCapped) {
    auto dir = tmpDir();
    SaveSystem ss(dir);
    for (int i = 0; i < 15; ++i)
        ss.addHighScore({"lvlA", i * 10, "2026", "P" + std::to_string(i)});
    auto scores = ss.loadHighScores("lvlA");
    ASSERT_FALSE(scores.empty());
    EXPECT_LE(scores.size(), 10u);               // capped at 10
    EXPECT_GE(scores.front().score, scores.back().score);  // sorted desc
    EXPECT_EQ(scores.front().score, 140);
    EXPECT_EQ(scores.front().name, "P14");       // name persisted with the score
    fs::remove_all(dir);
}
