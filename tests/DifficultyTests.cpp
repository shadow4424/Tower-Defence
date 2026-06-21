#include <gtest/gtest.h>
#include "td/core/Difficulty.hpp"

using namespace td;

TEST(Difficulty, EasyIsMoreForgiving) {
    auto e = difficultyParams(Difficulty::Easy);
    auto n = difficultyParams(Difficulty::Normal);
    auto h = difficultyParams(Difficulty::Hard);

    EXPECT_GT(e.startMoney, n.startMoney);
    EXPECT_GT(e.startLives, n.startLives);
    EXPECT_LT(e.healthScale, n.healthScale);
}

TEST(Difficulty, HardIsTougher) {
    auto n = difficultyParams(Difficulty::Normal);
    auto h = difficultyParams(Difficulty::Hard);

    EXPECT_LT(h.startMoney, n.startMoney);
    EXPECT_LT(h.startLives, n.startLives);
    EXPECT_GT(h.healthScale, n.healthScale);
}
