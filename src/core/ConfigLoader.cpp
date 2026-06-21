#include "td/core/ConfigLoader.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <stdexcept>

namespace td {

using json = nlohmann::json;
namespace fs = std::filesystem;

std::string ConfigLoader::resolveAssetPath(const std::string& rel) {
    // Search order: next to binary (argv[0] unknown here, so use cwd),
    // then ./assets/, ../../assets/ (for build-tree runs)
    std::vector<fs::path> candidates = {
        fs::current_path() / rel,
        fs::current_path() / "assets" / rel,
        fs::current_path() / ".." / ".." / "assets" / rel,
        fs::current_path() / ".." / "assets" / rel,
    };
    for (const auto& p : candidates)
        if (fs::exists(p)) return p.string();
    return rel; // fallback
}

std::vector<TowerType> ConfigLoader::loadTowerTypes(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Cannot open tower config: " + path);
    json j = json::parse(f);
    std::vector<TowerType> types;
    for (const auto& item : j) {
        TowerType tt;
        tt.id               = item.at("id").get<std::string>();
        tt.name             = item.value("name", tt.id);
        tt.baseCost         = item.value("baseCost", 100);
        tt.range            = item.value("range", 150.f);
        tt.damage           = item.value("damage", 25.f);
        tt.fireRate         = item.value("fireRate", 1.f);
        tt.projectileSpeed  = item.value("projectileSpeed", 300.f);
        tt.radius           = item.value("radius", 20.f);
        if (item.contains("color")) {
            auto c = item["color"];
            tt.r = c.value("r", 50);
            tt.g = c.value("g", 150);
            tt.b = c.value("b", 200);
        }
        if (item.contains("upgrades")) {
            for (const auto& u : item["upgrades"]) {
                TowerUpgradeTier tier;
                tier.damage          = u.value("damage", 0.f);
                tier.range           = u.value("range", 0.f);
                tier.fireRate        = u.value("fireRate", 0.f);
                tier.projectileSpeed = u.value("projectileSpeed", 0.f);
                tier.cost            = u.value("cost", 75);
                tt.upgrades.push_back(tier);
            }
        }
        types.push_back(std::move(tt));
    }
    return types;
}

std::vector<EnemyType> ConfigLoader::loadEnemyTypes(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Cannot open enemy config: " + path);
    json j = json::parse(f);
    std::vector<EnemyType> types;
    for (const auto& item : j) {
        EnemyType et;
        et.id        = item.at("id").get<std::string>();
        et.maxHealth = item.value("maxHealth", 100.f);
        et.speed     = item.value("speed", 80.f);
        et.radius    = item.value("radius", 14.f);
        et.reward    = item.value("reward", 10);
        et.shieldHp  = item.value("shieldHp", 0.f);
        et.regenRate = item.value("regenRate", 0.f);
        et.isBoss    = item.value("isBoss", false);
        if (item.contains("color")) {
            auto c = item["color"];
            et.r = c.value("r", 200);
            et.g = c.value("g", 50);
            et.b = c.value("b", 50);
        }
        types.push_back(et);
    }
    return types;
}

std::vector<WaveDef> ConfigLoader::loadWaves(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Cannot open level/wave config: " + path);
    json j = json::parse(f);
    std::vector<WaveDef> waves;
    for (const auto& wj : j.at("waves")) {
        WaveDef w;
        w.interWaveDelay = wj.value("interWaveDelay", 5.f);
        for (const auto& ej : wj.at("entries")) {
            SpawnEntry se;
            se.enemyTypeId = ej.at("enemyType").get<std::string>();
            se.count       = ej.value("count", 1);
            se.interval    = ej.value("interval", 1.5f);
            se.startDelay  = ej.value("startDelay", 0.f);
            w.entries.push_back(se);
        }
        waves.push_back(std::move(w));
    }
    return waves;
}

} // namespace td
