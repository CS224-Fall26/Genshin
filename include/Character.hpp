#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Entity.hpp"
#include "Element.hpp"
#include "Weapon.hpp"

class Enemy;


class Character : public Entity {
    protected:
        std::string name;
        Element element;
        Weapon weapon;          // composition
        float skillCooldown;    // seconds between skill uses
        float skillTimer;       // time left until the skill is ready
        sf::Texture texture;     // the image data
        sf::Sprite sprite;       // what is drawn
    public:
        Character(std::string name, Element element, Weapon weapon, sf::Vector2f position, int maxHp, float skillCooldown, const std::string& imagePath);
        virtual ~Character();

        void update(float dt) override;
        void draw(sf::RenderWindow& window) override;

        Character(const Character&) = delete;              
        Character& operator=(const Character&) = delete;

        virtual void useSkill(std::vector<Enemy*>& enemies) = 0;
        virtual void gainBeacon();
        virtual void tickSkill(float dt, std::vector<Enemy*>& enemies);

        // function overloading
        void attack(Enemy& target);
        void attack(Enemy& target, const Element& element);

        virtual void chargedAttack(Enemy& target);   
        bool skillReady() const;
        std::string getName() const;
        Element getElement() const;

        friend std::ostream& operator<<(std::ostream& os, const Character& c);
};
