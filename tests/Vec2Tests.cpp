/// Unit tests for td::Vec2 — arithmetic operators, length, normalisation, and distance.
#include <gtest/gtest.h>
#include "td/core/Vec2.hpp"
#include <cmath>

using td::Vec2;

TEST(Vec2, AddSubtract) {
    Vec2 a{3.f, 4.f}, b{1.f, 2.f};
    auto s = a + b; EXPECT_FLOAT_EQ(s.x, 4.f); EXPECT_FLOAT_EQ(s.y, 6.f);
    auto d = a - b; EXPECT_FLOAT_EQ(d.x, 2.f); EXPECT_FLOAT_EQ(d.y, 2.f);
}

TEST(Vec2, Scale) {
    Vec2 a{2.f, 3.f};
    auto s = a * 2.f; EXPECT_FLOAT_EQ(s.x, 4.f); EXPECT_FLOAT_EQ(s.y, 6.f);
}

TEST(Vec2, Length) {
    Vec2 a{3.f, 4.f};
    EXPECT_FLOAT_EQ(a.length(), 5.f);
}

TEST(Vec2, Normalize) {
    Vec2 a{3.f, 4.f};
    auto n = a.normalized();
    EXPECT_NEAR(n.length(), 1.f, 1e-5f);
    EXPECT_NEAR(n.x, 0.6f, 1e-5f);
    EXPECT_NEAR(n.y, 0.8f, 1e-5f);
}

TEST(Vec2, NormalizeZero) {
    // Zero vector must not produce NaN or divide-by-zero.
    Vec2 z{0.f, 0.f};
    auto n = z.normalized();
    EXPECT_FLOAT_EQ(n.x, 0.f);
    EXPECT_FLOAT_EQ(n.y, 0.f);
}

TEST(Vec2, Distance) {
    EXPECT_FLOAT_EQ(Vec2::distance({0.f,0.f},{3.f,4.f}), 5.f);
}
