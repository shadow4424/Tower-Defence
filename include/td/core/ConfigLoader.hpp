#pragma once
#include "td/core/Tower.hpp"
#include "td/core/Enemy.hpp"
#include "td/core/WaveManager.hpp"
#include <vector>
#include <string>

namespace td {

/// Parses game configuration from JSON files.
/// All load* methods throw std::runtime_error if the file is missing or malformed.
class ConfigLoader {
public:
    static std::vector<TowerType>  loadTowerTypes(const std::string& path);
    static std::vector<EnemyType>  loadEnemyTypes(const std::string& path);
    static std::vector<WaveDef>    loadWaves(const std::string& path);

    /// Resolves a relative asset path to an absolute one by searching several
    /// candidate directories (next to the binary, ./assets/, ../../assets/).
    /// Throws std::runtime_error if the file cannot be found in any location.
    static std::string resolveAssetPath(const std::string& relativePath);
};

} // namespace td
