#include "Character.hpp"
#include "Enemy.hpp"
// #include <string>
using namespace std;

Character::Character(string name, Element element, Weapon weapon, sf::Vector2f position, int maxHp, float skillCooldown, const std::string& imagePath):Entity(position, maxHp), name(name), element(element), weapon(weapon), skillCooldown(skillCooldown), skillTimer(0), sprite(texture){
    if (!texture.loadFromFile(imagePath))
        std::cout << "Could not load " << imagePath << std::endl;
    sprite.setTexture(texture, true);

    sf::Vector2u size = texture.getSize();           
    sprite.setOrigin({size.x / 2.f, size.y / 2.f});  

    sprite.setScale({0.25f, 0.25f});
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