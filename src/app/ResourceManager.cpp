#include "td/app/ResourceManager.hpp"
#include <raylib.h>
#include <stdexcept>

namespace td {

ResourceManager::~ResourceManager() {
    for (auto& [k, t] : textures_) UnloadTexture(t);
    for (auto& [k, s] : sounds_)   UnloadSound(s);
    for (auto& [k, f] : fonts_)    UnloadFont(f);
}

Texture2D& ResourceManager::texture(const std::string& path) {
    auto it = textures_.find(path);
    if (it != textures_.end()) return it->second;
    Texture2D t = LoadTexture(path.c_str());
    if (t.id == 0) throw std::runtime_error("Failed to load texture: " + path);
    return textures_[path] = t;
}

Sound& ResourceManager::sound(const std::string& path) {
    auto it = sounds_.find(path);
    if (it != sounds_.end()) return it->second;
    Sound s = LoadSound(path.c_str());
    return sounds_[path] = s;
}

Font& ResourceManager::font(const std::string& path, int size) {
    // Include size in the cache key so the same typeface at different sizes
    // are stored as separate entries.
    std::string key = path + ":" + std::to_string(size);
    auto it = fonts_.find(key);
    if (it != fonts_.end()) return it->second;
    Font f = LoadFontEx(path.c_str(), size, nullptr, 0);
    return fonts_[key] = f;
}

void ResourceManager::tryLoadSound(const std::string& path) {
    try { sound(path); } catch (...) {}
}

} // namespace td
