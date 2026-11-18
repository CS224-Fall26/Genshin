#pragma once
#include "Enemy.hpp"

class Boss: public Enemy{
private:
    float specialTimer;
public:
    Boss(sf::Vector2f position);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void specialMove();
};
