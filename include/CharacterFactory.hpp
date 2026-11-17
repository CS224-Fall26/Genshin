#pragma once
#include <string>
#include <SFML/Graphics.hpp>

class Character;

// builds a character from its name
// names: mitya, odette, yae miko, valeriy
// the game owns the returned pointer and returns nullptr for an unknown name.
class CharacterFactory {
    public:
        static Character* create(const std::string& name, sf::Vector2f position);
};
