#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Entity.hpp"
#include "Element.hpp"
#include "Weapon.hpp"

class Enemy;

// Playable character. Still abstract: each of the 4 characters writes its own useSkill().
class Character : public Entity {
protected:
    std::string name;
    Element element;
    Weapon weapon;          // composition: dies with the character
    float skillCooldown;    // seconds between skill uses
    float skillTimer;       // time left until the skill is ready
public:
    Character(std::string name, Element element, Weapon weapon, sf::Vector2f position, int maxHp, float skillCooldown);
    virtual ~Character();

    virtual void useSkill(std::vector<Enemy*>& enemies) = 0;

    // function overloading
    void attack(Enemy& target);
    void attack(Enemy& target, const Element& element);

    bool skillReady() const;
    std::string getName() const;
    Element getElement() const;

    friend std::ostream& operator<<(std::ostream& os, const Character& c);
};
