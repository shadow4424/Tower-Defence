#pragma once
#include "td/core/Vec2.hpp"
#include <vector>
#include <string>

namespace td {

/// Describes the role of a single grid tile.
/// Characters used in JSON map grids: '.' Buildable, '#' Path, 'X' Blocked, 'S' Spawn, 'G' Goal.
enum class TileType { Buildable, Path, Blocked, Spawn, Goal };

/// Holds the full level layout: tile grid, world-space waypoints, and coordinate helpers.
/// Tile storage is row-major: tiles[r * cols + c].
struct Map {
    int cols{0}, rows{0};
    float tileSize{64.f};
    std::vector<TileType> tiles;
    std::vector<Vec2>     waypoints;   // ordered world-space positions enemies follow

    // Grid ↔ world conversions
    Vec2 gridToWorld(int col, int row) const {
        return {col * tileSize + tileSize * 0.5f,
                row * tileSize + tileSize * 0.5f};
    }
    struct Cell { int col, row; };
    Cell worldToGrid(Vec2 pos) const {
        return {static_cast<int>(pos.x / tileSize),
                static_cast<int>(pos.y / tileSize)};
    }

    bool inBounds(int col, int row) const {
        return col >= 0 && col < cols && row >= 0 && row < rows;
    }
    TileType at(int col, int row) const {
        return tiles[row * cols + col];
    }
    bool isBuildable(int col, int row) const {
        return inBounds(col, row) && at(col, row) == TileType::Buildable;
    }

    /// Loads from a JSON file on disk; throws std::runtime_error on failure.
    static Map loadFromFile(const std::string& path);
    /// Loads from a JSON string; intended for unit tests to avoid file I/O.
    static Map loadFromString(const std::string& json);

    /// First waypoint — where enemies enter the map.
    Vec2 spawnPoint() const { return waypoints.empty() ? Vec2{} : waypoints.front(); }
    /// Last waypoint — reaching here costs the player a life.
    Vec2 goalPoint()  const { return waypoints.empty() ? Vec2{} : waypoints.back(); }
};

} // namespace td
