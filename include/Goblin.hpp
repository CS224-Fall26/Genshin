#pragma once
#include "Enemy.hpp"

// is faster, only attacks in close range, keeps chasing
class Goblin : public Enemy {
public:
    Goblin(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
