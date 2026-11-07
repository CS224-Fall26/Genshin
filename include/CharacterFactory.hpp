#pragma once
#include <string>
#include <SFML/Graphics.hpp>

class Character;

// Factory pattern: builds a character from its name.
// Names: "Mitya", "Odette", "YaeMiko", "Valeriy"
// The caller (Game) owns the returned pointer. Returns nullptr for an unknown name.
class CharacterFactory {
public:
    static Character* create(const std::string& name, sf::Vector2f position);
};
