//
// Created by dungcomputer on 12/7/2026.
//

#ifndef FRUITFALL_ASSETMANAGER_HPP
#define FRUITFALL_ASSETMANAGER_HPP

#include "SFML/Graphics/Texture.hpp"
#include "SFML/Graphics/Font.hpp"

namespace gfx {
    class AssetManager {
    public:
        explicit AssetManager(std::filesystem::path assets_root = "assets");

        const sf::Texture &texture(std::string_view name);

        const sf::Font &font(std::string_view name);

    private:
        std::filesystem::path assets_root_;
        std::unordered_map<std::string, std::unique_ptr<sf::Texture> > textures_;
        std::unordered_map<std::string, std::unique_ptr<sf::Font> > fonts_;
    };
} // gfx

#endif //FRUITFALL_ASSETMANAGER_HPP
