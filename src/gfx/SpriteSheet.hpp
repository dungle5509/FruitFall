//
// Created by dungcomputer on 12/7/2026.
//

#ifndef FRUITFALL_SPRITESHEET_HPP
#define FRUITFALL_SPRITESHEET_HPP

#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/System/Vector2.hpp"

namespace gfx::sprites {
    enum class Id {
        Player,
        Bomb,
        Apple,
        Pear,
        Orange,
    };

    struct Definition {
        sf::IntRect source_rect;
        sf::Vector2f display_size;
    };

    Definition definition(Id id);

    sf::Sprite create(Id id, const sf::Texture& texture);
}

#endif //FRUITFALL_SPRITESHEET_HPP
