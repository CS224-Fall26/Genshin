#pragma once
#include "Character.hpp"

class Mitya : public Character {
    private:
        int gradientBeacons;
        

    public:
        static const int MAX_BEACONS = 4;
        Mitya(sf::Vector2f position);
        Mitya();
        void useSkill(std::vector<Enemy*>& enemies) override;
        void chargedAttack(Enemy& target) override;  
        void gainBeacon() override;
        int getBeacons() const; 
        
};
