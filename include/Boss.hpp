#pragma once
#include "Enemy.hpp"

// large, high HP, strong attack and a special move (after wave 3)
class Boss : public Enemy {
public:
    Boss(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    void specialMove();
};
