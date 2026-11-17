#include "Weapon.hpp"

Weapon::Weapon(WeaponType type, int damage) : type(type), damage(damage){}

WeaponType Weapon::getType() const{
    return type;
}

int Weapon::getDamage() const{
    return damage;
}

Weapon& Weapon::operator+=(int bonus){
    if (bonus > 0){
        damage += bonus;
    }
    return *this;            //give back this same weapon
}