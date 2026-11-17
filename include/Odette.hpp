#pragma once
#include "Character.hpp"
#include "Enemy.hpp"

class Odette : public Character {
    private:
        bool skillActive;
        float skillTimeLeft;
        float skillTick; // time since the last damage
    public:
        Odette(sf::Vector2f position);
        Odette();
        void useSkill(std::vector<Enemy*>& enemies) override;
        void tickSkill(float dt, std::vector<Enemy*>& enemies) override;
};
