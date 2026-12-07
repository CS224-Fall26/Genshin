#include "Slime.hpp"

Slime::Slime(sf::Vector2f position): Enemy(position, 60, 5, 55.0f, "assets/slime.png", 0.16f){}

void Slime::update(float dt){
    if (!isAlive() || dt <= 0.0f) {
        return;
    }
    updateTimers(dt);
    moveTowardsTarget(dt, 30.0f);
    attackTarget(32.0f, 1.5f);
}

void Slime::draw(sf::RenderWindow& window){
    drawBody(window, 18.0f, sf::Color(80, 180, 255));
}
