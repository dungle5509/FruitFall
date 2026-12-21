//
// Created by dungcomputer on 12/7/2026.
//

#include "SpriteSheet.hpp"

#include "core/Config.hpp"

namespace gfx::sprites {
    namespace {
        Definition make_definition(sf::Vector2i top_left, sf::Vector2i source_size) {
            return {
                .source_rect = sf::IntRect{top_left, source_size},
                .display_size = sf::Vector2f{
                    static_cast<float>(source_size.x) * config::sprite_scale,
                    static_cast<float>(source_size.y) * config::sprite_scale
                },
            };
        }
    }

    Definition definition(Id id) {
        using enum Id;

        switch (id) {
            case Player:
                return make_definition({16, 0}, {32, 32});
            case Bomb:
                return make_definition({0, 0}, {16, 16});
            case Apple:
                return make_definition({48, 0}, {16,16});
            case Pear:
                return make_definition({0, 16}, {16, 16});
            case Orange:
                return make_definition({48, 16}, {16, 16});
        }

        return make_definition({0, 0}, {16, 16});
    }

    sf::Sprite create(Id id, const sf::Texture &texture) {
        const auto def = definition(id);

        sf::Sprite sprite(texture);
        sprite.setTextureRect(def.source_rect);
        sprite.setScale({def.display_size.x / static_cast<float>(def.source_rect.size.x),
                         def.display_size.y / static_cast<float>(def.source_rect.size.y)});

        return sprite;
    }

}
