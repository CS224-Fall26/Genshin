#pragma once
#include "Character.hpp"

// Electro, Catalyst 
class YaeMiko : public Character {
public:
    YaeMiko(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void useSkill(std::vector<Enemy*>& enemies) override;
};
