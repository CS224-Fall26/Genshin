#pragma once
#include <string>
#include "Entity.hpp"
#include "Element.hpp"

class Character;


class Enemy : public Entity{
protected:
    Character* target;
    int damage;
    float speed;
    float attackTimer;
    Element lastElement;
    float lastElementTimer;
    float prismTimer;
    static int enemyCount;
    sf::Texture texture;
    sf::Sprite sprite;
    bool hasSprite;


    void updateTimers(float dt);
    void moveTowardsTarget(float dt, float stoppingDistance);
    bool targetIsInRange(float range) const;
    void attackTarget(float range, float cooldown);
    void drawBody(sf::RenderWindow& window, float radius, const sf::Color& color);
public:
    Enemy(sf::Vector2f position, int maxHp, int damage, float speed, const std::string& imagePath = "", float spriteScale = 0.25f);
    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;
    ~Enemy() override;
    void takeDamage(int amount) override;
    void takeDamage(int amount, const Element& element) override;
    bool reaction(const Element& currentElement) const;
    void setTarget(Character* target);
    bool hasPrism() const;
    static int getEnemyCount();
};
