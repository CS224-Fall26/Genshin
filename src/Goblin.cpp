#include "Goblin.hpp"

Goblin::Goblin(sf::Vector2f position): Enemy(position, 100, 10, 100.0f, "assets/hilichurl.png", 0.22f){}

void Goblin::update(float dt){
    if (!isAlive() || dt <= 0.0f) {
        return;
    }
    updateTimers(dt);
    moveTowardsTarget(dt, 35.0f);
    attackTarget(37.0f, 0.8f);
}

void Goblin::draw(sf::RenderWindow& window){
    drawBody(window, 22.0f, sf::Color(90, 200, 90));
}
