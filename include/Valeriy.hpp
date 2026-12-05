#pragma once
#include "Character.hpp"

class Valeriy : public Character {
    private:
        bool shieldActive;
        float shieldTimeLeft;
        float shieldTick;
    public:
        Valeriy();
        Valeriy(sf::Vector2f position);
        void useSkill(std::vector<Enemy*>& enemies) override;
        void tickSupport(float dt, Character& active) override;
};
