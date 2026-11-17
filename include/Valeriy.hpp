#pragma once
#include "Character.hpp"

class Valeriy : public Character {
public:
    Valeriy(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void useSkill(std::vector<Enemy*>& enemies) override;
};
