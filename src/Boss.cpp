#include "Boss.hpp"
#include "Character.hpp"

Boss::Boss(sf::Vector2f position): Enemy(position, 500, 20, 40.0f, "assets/mitachurl.png", 0.35f), specialTimer(5.0f){}

void Boss::update(float dt){
    if (!isAlive() || dt <= 0.0f) {
        return;
    }
    updateTimers(dt);
    specialTimer = specialTimer - dt;
    if (specialTimer < 0.0f) {
        specialTimer = 0.0f;
    }
    moveTowardsTarget(dt, 60.0f);
    attackTarget(62.0f, 1.5f);
    specialMove();
}

void Boss::draw(sf::RenderWindow& window){
    drawBody(window, 42.0f, sf::Color(210, 70, 70));
}

void Boss::specialMove(){
    if (!isAlive()){
        return;
    }
    if (specialTimer > 0.0f){
        return;
    }
    if (!targetIsInRange(140.0f)){
        return;
    }
    target->takeDamage(damage*2);
    specialTimer=5.0f;
}
