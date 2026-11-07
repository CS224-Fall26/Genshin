#pragma once

enum class WeaponType { Catalyst, Sword };

// Owned by a Character (composition)
class Weapon {
private:
    WeaponType type;
    int damage;
public:
    Weapon(WeaponType type, int damage);
    WeaponType getType() const;
    int getDamage() const;

    Weapon& operator+=(int bonus);   // upgrade the damage
};
