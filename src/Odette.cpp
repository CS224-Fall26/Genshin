#include "Odette.hpp"

Odette::Odette(sf::Vector2f position): Character("Odette", Element(ElementType::Cryo), Weapon(WeaponType::Sword, 30), position, 100, 5.f, "assets/odette.png"), skillActive(false), skillTimeLeft(0.f), skillTick(0.f){}
Odette::Odette(): Odette(sf::Vector2f{0.f, 0.f}){}

void Odette::useSkill(std::vector<Enemy*>& enemies){
    if (!skillReady() || skillActive){
        return;
    }
    skillActive = true;
    skillTimeLeft = 3.05f;
    skillTick = 0.f;
    skillTimer = skillCooldown;

}

void Odette::tickSkill(float dt, std::vector<Enemy*>& enemies){

    if (!skillActive){
        return;
    }
    skillTimeLeft -= dt;
    skillTick += dt;
    if (skillTick >= 1.f){
        skillTick -= 1.f;
        for (size_t i = 0; i < enemies.size(); i++){
            Enemy* enemy = enemies[i];
            if (enemy->isAlive()){
                float dx = enemy->getPosition().x - position.x;
                float dy = enemy->getPosition().y - position.y;
                if (dx*dx + dy*dy <= 200.f * 200.f){
                    enemy->takeDamage(10, element);

                }
                
            }
        }
    }

    if (skillTimeLeft <=0.f){
        skillActive = false;
    }
}
