#include "EnemyFactory.hpp"
#include "Slime.hpp"
#include "Goblin.hpp"
#include "Boss.hpp"
using namespace std;

Enemy* EnemyFactory::create(const string& type, sf::Vector2f position){
    if (type == "slime")  return new Slime(position);
    if (type == "goblin") return new Goblin(position);
    if (type == "boss")   return new Boss(position);

    return nullptr;
}