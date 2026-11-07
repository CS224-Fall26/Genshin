#pragma once
#include <SFML/Graphics.hpp>
#include "Element.hpp"

// Base class for everything in the arena. Abstract (pure virtual update/draw).
class Entity {
protected:
    sf::Vector2f position;
    int hp;
    int maxHp;
    static int entityCount;   // how many entities exist
public:
    Entity(sf::Vector2f position, int maxHp);
    virtual ~Entity();

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

    // function overloading
    virtual void takeDamage(int amount);
    virtual void takeDamage(int amount, const Element& element);

    bool isAlive() const;
    int getHp() const;
    sf::Vector2f getPosition() const;
    static int getEntityCount();
};
