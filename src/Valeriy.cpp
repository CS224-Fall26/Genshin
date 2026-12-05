#include "Valeriy.hpp"
#include "Enemy.hpp"

Valeriy::Valeriy():Valeriy(sf::Vector2f{0.f, 0.f}){}
Valeriy::Valeriy(sf::Vector2f position): Character("Valeriy", Element(ElementType::Electro), Weapon(WeaponType::Sword, 30), position, 100, 5.f, "assets/valeriy.png"), shieldActive(false), shieldTimeLeft(0.f), shieldTick(0.f){}



void Valeriy::useSkill(std::vector<Enemy*>& enemies){
    if (!skillReady() || shieldActive){ 
        return;
    }
    shieldActive = true;
    shieldTimeLeft = 6.05f;
    shieldTick = 0.f;
    skillTimer = skillCooldown;
    addShield(20, 40);    
}
void Valeriy::tickSupport(float dt, Character& active){
    if (!shieldActive){ 
        return;
    }


    shieldTimeLeft -= dt;
    shieldTick += dt;
    if (shieldTick >= 1.f){
        shieldTick -= 1.f;
        active.addShield(10, 40);    // adds shield to whoever is active
    }
    if (shieldTimeLeft <= 0.f){
        shieldActive = false;
    
    }
}