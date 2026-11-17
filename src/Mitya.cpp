#include "Mitya.hpp"
#include "Enemy.hpp"


Mitya::Mitya(sf::Vector2f position): Character("Mitya", Element(ElementType::Electro), Weapon(WeaponType::Catalyst, 20), position, 100, 5.f, "assets/mitya.png"),gradientBeacons(0){} // 20 base dmg, 100 hp

Mitya::Mitya(): Mitya(sf::Vector2f{0.f, 0.f}){}

void Mitya::useSkill(std::vector<Enemy*>& enemies){
    if (!skillReady()){
        return;
    }
    gainBeacon();
    gainBeacon();
    skillTimer = skillCooldown;
}

void Mitya::chargedAttack(Enemy& target){
    if (gradientBeacons == 0){
        attack(target);
        return;
    }

    target.takeDamage(weapon.getDamage() * gradientBeacons, element); // the damage a target takes is increased depending upon how many beacons have been accumulated
    gradientBeacons = 0;
}

void Mitya::gainBeacon(){
    if (gradientBeacons < MAX_BEACONS){
        gradientBeacons++;   // a beacon is only gained when stellar-conduct reaction occurs, max 4 beacons can be generated
    }
    
}

int Mitya::getBeacons() const {
    return gradientBeacons;
}