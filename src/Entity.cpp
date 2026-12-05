#include "Entity.hpp"


int Entity::entityCount = 0;

Entity::Entity(sf::Vector2f position, int maxHp) :position(position), hp(maxHp), maxHp(maxHp){
    entityCount++;
}


void Entity::heal(int amount){  
    if (amount <= 0 || !isAlive()){ 
        return;
    }
    hp += amount;
    if (hp > maxHp){ 
        hp = maxHp;  
    }            
}

void Entity::takeDamage(int amount){
    hp -= amount;
    if (hp < 0){
        hp = 0;
    }

}

void Entity::takeDamage(int amount, const Element& element){
    if (element == ElementType::None){
        hp -= amount;
    }
    else if (element == ElementType::Cryo){
        hp -= amount*2;               //Cryo does double the normal attack damage
    }
    else{
        hp -= amount*3;              //Electro does triple the damage
    }
    if (hp < 0){
        hp = 0;
    }
}

bool Entity::isAlive() const{
    if (hp > 0){
        return true;
    }
    return false;
}
int Entity::getHp() const{
    return hp;

}
sf::Vector2f Entity::getPosition() const{
    return position;
}
int Entity::getEntityCount(){
    return entityCount;
}
Entity::~Entity(){
    entityCount--;
}