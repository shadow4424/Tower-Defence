/// Unit tests for Map loading, tile classification, and coordinate conversions.
/// Uses loadFromString to avoid file I/O in tests.
#include <gtest/gtest.h>
#include "td/core/Map.hpp"

using td::Map, td::TileType;

// 3×3 map used across multiple tests:
//   S # .
//   . . .
//   . . G
static const char* kMapJson = R"({
  "tileSize": 64,
  "grid": [
    "S#.",
    "...",
    "..G"
  ],
  "waypoints": [[0,0],[1,0],[2,2]]
})";

TEST(Map, LoadFromString) {
    auto m = Map::loadFromString(kMapJson);
    EXPECT_EQ(m.cols, 3);
    EXPECT_EQ(m.rows, 3);
    EXPECT_FLOAT_EQ(m.tileSize, 64.f);
}

TEST(Map, TileTypes) {
    auto m = Map::loadFromString(kMapJson);
    EXPECT_EQ(m.at(0,0), TileType::Spawn);
    EXPECT_EQ(m.at(1,0), TileType::Path);
    EXPECT_EQ(m.at(2,0), TileType::Buildable);
    EXPECT_EQ(m.at(2,2), TileType::Goal);
}

TEST(Map, BuildableCheck) {
    auto m = Map::loadFromString(kMapJson);
    EXPECT_TRUE(m.isBuildable(2,0));
    EXPECT_FALSE(m.isBuildable(0,0)); // Spawn is not buildable
    EXPECT_FALSE(m.isBuildable(1,0)); // Path is not buildable
}

TEST(Map, Waypoints) {
    auto m = Map::loadFromString(kMapJson);
    ASSERT_EQ(m.waypoints.size(), 3u);
    // Waypoint [col=0, row=0] → world centre = (0*64+32, 0*64+32)
    EXPECT_FLOAT_EQ(m.waypoints[0].x, 32.f);
    EXPECT_FLOAT_EQ(m.waypoints[0].y, 32.f);
}

TEST(Map, CoordConversions) {
    auto m = Map::loadFromString(kMapJson);
    auto w = m.gridToWorld(2, 1);
    EXPECT_FLOAT_EQ(w.x, 2*64.f + 32.f);
    EXPECT_FLOAT_EQ(w.y, 1*64.f + 32.f);

    auto c = m.worldToGrid(w);
    EXPECT_EQ(c.col, 2);
    EXPECT_EQ(c.row, 1);
}

TEST(Map, SpawnGoal) {
    auto m = Map::loadFromString(kMapJson);
    EXPECT_FLOAT_EQ(m.spawnPoint().x, 32.f);
    EXPECT_FLOAT_EQ(m.goalPoint().x,  2*64.f + 32.f);
}

TEST(Map, InvalidJsonThrows) {
    EXPECT_THROW(Map::loadFromString("{invalid}"), std::exception);
}

TEST(Map, MissingWaypointsThrows) {
    EXPECT_THROW(Map::loadFromString(R"({"tileSize":64,"grid":["..."],"waypoints":[]})"),
                 std::runtime_error);
}
