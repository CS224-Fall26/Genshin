#include "YaeMiko.hpp"
#include "Enemy.hpp"
YaeMiko::YaeMiko(): YaeMiko(sf::Vector2f{0.f, 0.f}){}
YaeMiko::YaeMiko(sf::Vector2f position):Character("Yae Miko", Element(ElementType::Electro), Weapon(WeaponType::Catalyst, 20), position, 100, 5.f, "assets/yaemiko.png"), summonActive(false), summonTimeLeft(0.f), healTick(0.f), summonPosition(position){}


void YaeMiko::useSkill(std::vector<Enemy*>& enemies){
    if (!skillReady() || summonActive) return;

    summonActive = true;
    summonTimeLeft = 6.05f;
    healTick = 0.f;
    summonPosition = position;         //summon stays in one place 
    skillTimer = skillCooldown;

    for (size_t i = 0; i < enemies.size(); i++){      
        Enemy* enemy = enemies[i];
        if (!enemy->isAlive()){ 
            continue;
        }
        float dx = enemy->getPosition().x - summonPosition.x;
        float dy = enemy->getPosition().y - summonPosition.y;
        if (dx * dx + dy * dy <= 200.f * 200.f){
            enemy->takeDamage(15, element);
        }
    }
}


void YaeMiko::tickSupport(float dt, Character& active){  //heals the active character 

    if (!summonActive){ 
        return;
    }

    summonTimeLeft -= dt;
    healTick += dt;
    if (healTick >= 1.f){
        healTick -= 1.f;
        active.heal(5);

    }
    if (summonTimeLeft <= 0.f){
        summonActive = false;
    }
}
void YaeMiko::draw(sf::RenderWindow& window){
    Character::draw(window);            //her sprite

    if (summonActive){             //her totem's sprite
        sf::CircleShape aura(42.f);
        aura.setOrigin(sf::Vector2f{42.f, 42.f});
        aura.setPosition(summonPosition);
        aura.setFillColor(sf::Color(255, 200, 60, 45));
        aura.setOutlineColor(sf::Color(255, 215, 90, 180));
        aura.setOutlineThickness(2.f);
        window.draw(aura);

        sf::CircleShape totem(16.f);
        totem.setOrigin(sf::Vector2f{16.f, 16.f});
        totem.setPosition(summonPosition);
        totem.setFillColor(sf::Color(255, 200, 60));
        totem.setOutlineColor(sf::Color::White);
        totem.setOutlineThickness(2.f);
        window.draw(totem);

    }
}