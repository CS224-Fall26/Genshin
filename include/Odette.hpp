#pragma once
#include "Character.hpp"

class Odette : public Character {
public:
    Odette(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void useSkill(std::vector<Enemy*>& enemies) override;
};
