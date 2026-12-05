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
        int shield;              // character's shield
        sf::Texture texture;     // the image data
        sf::Sprite sprite;       // what is drawn
        sf::Texture shieldTexture;  //shield's image data
        sf::Sprite shieldSprite;  

    public:
        Character(std::string name, Element element, Weapon weapon, sf::Vector2f position, int maxHp, float skillCooldown, const std::string& imagePath);
        virtual ~Character();

        void update(float dt);
        void draw(sf::RenderWindow& window);

        Character(const Character&) = delete;              
        Character& operator=(const Character&) = delete;

        using Entity::takeDamage;                      // keeps the element version visible
        void takeDamage(int amount) override;
        void addShield(int amount, int maxShield);
        void clearShield();  
        int getShield() const;
        virtual void useSkill(std::vector<Enemy*>& enemies) = 0;
        virtual void gainBeacon();
        virtual void tickSkill(float dt, std::vector<Enemy*>& enemies);
        virtual void tickSupport(float dt, Character& active);

        // function overloading
        void attack(Enemy& target);
        void attack(Enemy& target, const Element& element);

        virtual void chargedAttack(Enemy& target);   
        bool skillReady() const;
        std::string getName() const;
        Element getElement() const;

        friend std::ostream& operator<<(std::ostream& os, const Character& c);
};
