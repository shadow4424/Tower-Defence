/// Unit tests for Economy — money, lives, score, and game-over detection.
#include <gtest/gtest.h>
#include "td/core/Economy.hpp"

using td::Economy;

TEST(Economy, InitialState) {
    Economy e(200, 20);
    EXPECT_EQ(e.money(), 200);
    EXPECT_EQ(e.lives(), 20);
    EXPECT_EQ(e.score(), 0);
    EXPECT_FALSE(e.isGameOver());
}

TEST(Economy, SpendSuccess) {
    Economy e(200, 20);
    EXPECT_TRUE(e.spend(50));
    EXPECT_EQ(e.money(), 150);
}

TEST(Economy, SpendFail) {
    // Spending more than available must return false and leave money unchanged.
    Economy e(30, 20);
    EXPECT_FALSE(e.spend(50));
    EXPECT_EQ(e.money(), 30);
}

TEST(Economy, CanAfford) {
    Economy e(100, 20);
    EXPECT_TRUE(e.canAfford(100));
    EXPECT_FALSE(e.canAfford(101));
}

TEST(Economy, AddReward) {
    // Killing an enemy both adds money and increments score by the same amount.
    Economy e(0, 20);
    e.addReward(50);
    EXPECT_EQ(e.money(), 50);
    EXPECT_EQ(e.score(), 50);
}

TEST(Economy, LoseLife) {
    Economy e(0, 3);
    e.loseLife();
    EXPECT_EQ(e.lives(), 2);
    EXPECT_FALSE(e.isGameOver());
    e.loseLife(2);
    EXPECT_TRUE(e.isGameOver());
}

TEST(Economy, LivesFloorAtZero) {
    // Losing more lives than remaining must not underflow below zero.
    Economy e(0, 1);
    e.loseLife(100);
    EXPECT_EQ(e.lives(), 0);
    EXPECT_TRUE(e.isGameOver());
}
