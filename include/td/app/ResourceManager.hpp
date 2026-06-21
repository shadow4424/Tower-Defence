#pragma once
#include <raylib.h>
#include <string>
#include <unordered_map>

namespace td {

/// Cache for raylib assets. Each asset is loaded from disk on first request
/// and returned from the cache on subsequent calls. All assets are unloaded
/// in the destructor, so the raylib audio/graphics device must still be open.
class ResourceManager {
public:
    ResourceManager() = default;
    ~ResourceManager();

    /// Returns a cached Texture2D, loading it from disk if not yet cached.
    /// Throws std::runtime_error if the texture cannot be loaded.
    Texture2D& texture(const std::string& path);

    /// Returns a cached Sound, loading it from disk if not yet cached.
    Sound&     sound(const std::string& path);

    /// Returns a cached Font at the requested pixel size.
    /// Cache key is "path:size", so the same file loaded at different sizes
    /// produces independent entries.
    Font&      font(const std::string& path, int size = 20);

    /// Attempts to load a sound into the cache; silently does nothing if the file is missing.
    void tryLoadSound(const std::string& path);

private:
    std::unordered_map<std::string, Texture2D> textures_;
    std::unordered_map<std::string, Sound>     sounds_;
    std::unordered_map<std::string, Font>      fonts_;
};

} // namespace td
