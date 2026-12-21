//
// Created by dungcomputer on 12/7/2026.
//

#include "AssetManager.hpp"

namespace gfx {
    namespace {
        template<typename Asset, typename Loader>
        Asset &load_cached(
            std::unordered_map<std::string, std::unique_ptr<Asset> > &cache,
            const std::filesystem::path &path,
            std::string_view kind,
            Loader load) {
            const std::string key = path.filename().string();

            if (const auto found = cache.find(key); found != cache.end()) {
                return *found->second;
            }

            auto loaded = std::make_unique<Asset>();
            if (!load(*loaded)) {
                throw std::runtime_error("Failed to load " + std::string(kind) + " '" + path.string() + "'");
            }

            auto &slot = cache[key];
            slot = std::move(loaded);
            return *slot;
        }
    }

    AssetManager::AssetManager(std::filesystem::path assets_root) : assets_root_(std::move(assets_root)) {
    }

    const sf::Texture &AssetManager::texture(std::string_view name) {
        const std::filesystem::path path = assets_root_ / std::string(name);

        return load_cached<sf::Texture>(textures_, path, "texture", [&path](sf::Texture &texture) {
            return texture.loadFromFile(path);
        });
    }

    const sf::Font &AssetManager::font(std::string_view name) {
        const std::filesystem::path path = assets_root_ / std::string(name);

        return load_cached<sf::Font>(fonts_, path, "font", [&path](sf::Font &font) {
            return font.openFromFile(path);
        });
    }
} // gfx
