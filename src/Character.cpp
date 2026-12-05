#include "Character.hpp"
#include "Enemy.hpp"
// #include <string>
using namespace std;

Character::Character(string name, Element element, Weapon weapon, sf::Vector2f position, int maxHp, float skillCooldown, const std::string& imagePath):Entity(position, maxHp), name(name), element(element), weapon(weapon), skillCooldown(skillCooldown), skillTimer(0), shield(0), sprite(texture), shieldSprite(shieldTexture){
    if (!texture.loadFromFile(imagePath))
        std::cout << "Could not load " << imagePath << std::endl;
    sprite.setTexture(texture, true);

    sf::Vector2u size = texture.getSize();           
    sprite.setOrigin({size.x / 2.f, size.y / 2.f});  

    sprite.setScale({0.25f, 0.25f});

    if (!shieldTexture.loadFromFile("assets/shield.png")){
        std::cout << "Could not load assets/shield.png" << std::endl;
    }
    shieldSprite.setTexture(shieldTexture, true);

    sf::Vector2u shieldSize = shieldTexture.getSize();
    shieldSprite.setOrigin({shieldSize.x/2.f, shieldSize.y/2.f});   
    shieldSprite.setScale({0.5f, 0.5f});                                
}

Character::~Character(){}

void Character::gainBeacon(){}

void Character::update(float dt){

    float speed = 200.f;                                     
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) position.y -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) position.y += speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) position.x -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) position.x += speed * dt;

    if (skillTimer > 0) skillTimer -= dt;                    
}

void Character::draw(sf::RenderWindow& window){
    sprite.setPosition(position);
    window.draw(sprite);

    if (shield > 0){
        shieldSprite.setPosition(position);    
        window.draw(shieldSprite);
    }
}



void Character::takeDamage(int amount){
    if (shield > 0){
        int absorbed = 0;
        if (amount < shield){
            absorbed = amount;
        }
        else{
            absorbed = shield;
        }
        shield -= absorbed;
        amount -= absorbed;
    }
    if (amount > 0) {
        Entity::takeDamage(amount);   // character takes less damage
    }   
}

void Character::addShield(int amount, int maxShield){
    if (amount <= 0 || !isAlive()){ 
        return;
    }
    shield += amount;
    if (shield > maxShield){
        shield = maxShield;

    }   
}


int Character::getShield() const{
    return shield;
}



void Character::clearShield(){ 
    shield = 0;
}
void Character::attack(Enemy& target){
    target.takeDamage(weapon.getDamage());   // normal attack


}

void Character::attack(Enemy& target, const Element& element){
    target.takeDamage(weapon.getDamage(), element); // skill
}

void Character::chargedAttack(Enemy& target){
    attack(target);

}
bool Character::skillReady() const{
    if (skillTimer <= 0){    
        return true;
    }
    return false;
    
}
string Character::getName() const{
    return name;

}
Element Character::getElement() const{
    return element;
}

ostream& operator<<(ostream& os, const Character& c){
    os << c.name << " (" << c.element.getName() << ") HP: " << c.hp;
    return os;
}

void Character::tickSkill(float dt, std::vector<Enemy*>& enemies){}
void Character::tickSupport(float dt, Character& active){}