#pragma once
#include "Entity.hpp"
#include "Element.hpp"

class Character;

// Base enemy. Abstract (update/draw still pure virtual from Entity).
class Enemy : public Entity {
protected:
    Character* target;        // association: points to a character, does not own it
    int damage;
    float speed;
    Element lastElement;      // last element that hit this enemy
    float lastElementTimer;   // time left to combine it with another element
    float prismTimer;         // time left of Stellar-Conduct (extra damage taken)
    static int enemyCount;
public:
    Enemy(sf::Vector2f position, int maxHp, int damage, float speed);
    virtual ~Enemy();

    using Entity::takeDamage;                                  // keep both overloads visible
    void takeDamage(int amount, const Element& element) override;   // checks Stellar-Conduct

    void setTarget(Character* target);
    bool hasPrism() const;
    static int getEnemyCount();
};
