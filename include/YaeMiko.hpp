#pragma once
#include "Character.hpp"

class YaeMiko : public Character {        //Yae Miko summons a totem which deals damage upon initial summoning and heals the active character throughout its duration
    private:
        bool summonActive;
        float summonTimeLeft;
        float healTick;
        sf::Vector2f summonPosition;
    public:
        YaeMiko();
        YaeMiko(sf::Vector2f position);
        
        void useSkill(std::vector<Enemy*>& enemies) override;
        void tickSupport(float dt, Character& active) override;
        void draw(sf::RenderWindow& window) override;
};
