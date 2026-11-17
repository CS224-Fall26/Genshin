#pragma once
#include "Enemy.hpp"


class Slime: public Enemy{
public:
    Slime(sf::Vector2f position);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
