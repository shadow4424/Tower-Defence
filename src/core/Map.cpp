#include "td/core/Map.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace td {

using json = nlohmann::json;

/// Maps the single-character grid symbols used in JSON map files to TileType values.
static TileType charToTile(char c) {
    switch (c) {
        case '.': return TileType::Buildable;
        case '#': return TileType::Path;
        case 'X': return TileType::Blocked;
        case 'S': return TileType::Spawn;
        case 'G': return TileType::Goal;
        default:  return TileType::Buildable;
    }
}

/// Builds a Map from a parsed JSON object.
/// Waypoints in JSON are [col, row] grid indices; we convert them to world-space
/// tile centres by multiplying by tileSize and adding a half-tile offset.
static Map parseJson(const json& j) {
    Map m;
    m.tileSize = j.value("tileSize", 64.f);
    const auto& grid = j.at("grid");
    m.rows = static_cast<int>(grid.size());
    m.cols = m.rows > 0 ? static_cast<int>(grid[0].get<std::string>().size()) : 0;
    m.tiles.reserve(m.rows * m.cols);
    for (const auto& rowStr : grid) {
        for (char c : rowStr.get<std::string>())
            m.tiles.push_back(charToTile(c));
    }
    for (const auto& wp : j.at("waypoints")) {
        float wx = wp[0].get<float>() * m.tileSize + m.tileSize * 0.5f;
        float wy = wp[1].get<float>() * m.tileSize + m.tileSize * 0.5f;
        m.waypoints.push_back({wx, wy});
    }
    if (m.waypoints.empty())
        throw std::runtime_error("Map has no waypoints");
    return m;
}

Map Map::loadFromFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Cannot open map: " + path);
    json j = json::parse(f);
    return parseJson(j);
}

Map Map::loadFromString(const std::string& jsonStr) {
    return parseJson(json::parse(jsonStr));
}

} // namespace td
