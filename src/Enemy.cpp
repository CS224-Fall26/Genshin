#include "Enemy.hpp"
#include "Character.hpp"
#include <cmath>
#include <iostream>
using namespace std;

int Enemy::enemyCount=0;

Enemy::Enemy(sf::Vector2f position, int maxHp, int damage, float speed, const std::string& imagePath, float spriteScale): Entity(position, maxHp), target(nullptr), damage(damage), speed(speed), attackTimer(0.0f), lastElement(ElementType::None), lastElementTimer(0.0f), prismTimer(0.0f), sprite(texture), hasSprite(false){
    enemyCount++;
    if (!imagePath.empty()) {
        if (texture.loadFromFile(imagePath)) {
            sprite.setTexture(texture, true);
            sf::Vector2u size = texture.getSize();
            sprite.setOrigin(sf::Vector2f{size.x/2.f, size.y/2.f});
            sprite.setScale(sf::Vector2f{spriteScale, spriteScale});
            hasSprite = true;

        }
        else {
            cout << "Could not load " << imagePath << std::endl;
        }
    }
}

Enemy::~Enemy(){
    enemyCount--;

}

void Enemy::updateTimers(float dt){
    attackTimer = attackTimer - dt;
    if (attackTimer < 0.0f) {
        attackTimer = 0.0f;
    }
    lastElementTimer = lastElementTimer - dt;
    if (lastElementTimer <= 0.0f) {
        lastElementTimer = 0.0f;
        lastElement = Element(ElementType::None);

    }
    prismTimer = prismTimer - dt;
    if (prismTimer < 0.0f) {
        prismTimer = 0.0f;
    }
}

bool Enemy::targetIsInRange(float range) const{
    if (target == nullptr) {
        return false;
    }
    if (!target->isAlive()) {
        return false;
    }

    sf::Vector2f targetPosition = target->getPosition();
    float differenceX = targetPosition.x - position.x;
    float differenceY = targetPosition.y - position.y;
    float distance = std::sqrt(differenceX * differenceX + differenceY * differenceY);
    return distance <= range;
}

void Enemy::moveTowardsTarget(float dt, float stoppingDistance){
    if (target == nullptr) {
        return;
    }
    if (!target->isAlive()) {
        return;
    }

    sf::Vector2f targetPosition = target->getPosition();
    float differenceX = targetPosition.x - position.x;
    float differenceY = targetPosition.y - position.y;
    float distance = std::sqrt(differenceX * differenceX + differenceY * differenceY);

    if (distance <= stoppingDistance) {
        return;
    }

    float movement = speed * dt;
    float remainingDistance = distance - stoppingDistance;
    if (movement > remainingDistance) {
        movement = remainingDistance;
    }

    float directionX = differenceX / distance;
    float directionY = differenceY / distance;
    position.x = position.x + directionX * movement;
    position.y = position.y + directionY * movement;
}

void Enemy::attackTarget(float range, float cooldown){
    if (attackTimer > 0.0f) {
        return;
    }
    if (!targetIsInRange(range)) {
        return;
    }

    target->takeDamage(damage);
    attackTimer = cooldown;
}

void Enemy::takeDamage(int amount){
    if (amount <= 0 || !isAlive()) {
        return;
    }
    if (hasPrism()) {
        amount = amount * 2;
    }
    Entity::takeDamage(amount);
}

void Enemy::takeDamage(int amount, const Element& element){
    if (amount <= 0 || !isAlive()) {
        return;
    }

    ElementType incomingType = element.getType();

    if (reaction(element)) {
        prismTimer = 5.0f;
        lastElement = Element(ElementType::None);
        lastElementTimer = 0.0f;
    }
    else if (incomingType != ElementType::None) {
        lastElement = element;
        lastElementTimer = 4.0f;
    }

    if (hasPrism()) {
        amount = amount * 2;
    }
    Entity::takeDamage(amount, element);
}

bool Enemy::reaction(const Element& currentElement) const{
    if (!isAlive()) {
        return false;
    }
    if (lastElementTimer <= 0.0f) {
        return false;
    }

    ElementType previousType = lastElement.getType();
    ElementType currentType = currentElement.getType();

    if (previousType == ElementType::Cryo && currentType == ElementType::Electro) {
        return true;
    }
    if (previousType == ElementType::Electro && currentType == ElementType::Cryo) {
        return true;
    }

    return false;
}

void Enemy::setTarget(Character* target){
    this->target = target;
}

bool Enemy::hasPrism() const{
    return prismTimer > 0.0f;
}

int Enemy::getEnemyCount(){
    return enemyCount;
}

void Enemy::drawBody(sf::RenderWindow& window, float radius, const sf::Color& color){
    if (!isAlive()){
        return;
    }

    if (hasSprite){
        sprite.setPosition(position);
        if (hasPrism()) {
            sprite.setColor(sf::Color(200, 120, 255));
        }
        else {
            sprite.setColor(sf::Color::White);
        }
        window.draw(sprite);
        return;
    }

    sf::CircleShape body(radius);
    body.setOrigin(sf::Vector2f(radius, radius));
    body.setPosition(position);
    body.setFillColor(color);
    if (hasPrism()) {
        body.setFillColor(sf::Color(200, 120, 255));
    }
    window.draw(body);

}
