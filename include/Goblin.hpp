#pragma once
#include "Enemy.hpp"

// faster, close range, keeps chasing
class Goblin : public Enemy {
public:
    Goblin(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
