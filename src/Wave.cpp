#include "Wave.hpp"
#include "Enemy.hpp"
#include "Boss.hpp"
#include "EnemyFactory.hpp"
using namespace std;

// spots around the right side and the edges of the arena,
// far from where the heroes start (left side)
static const sf::Vector2f SPAWN_POINTS[] = {
    {1150.f, 120.f}, {1150.f, 600.f}, {1150.f, 360.f}, {900.f, 80.f},
    {900.f, 640.f},  {640.f, 60.f},   {640.f, 660.f},  {1000.f, 240.f}
};
static const int SPAWN_POINT_COUNT = 8;

Wave::Wave(int number) : number(number), boss(nullptr), spawnIndex(0){
    if (number == 1){
        addEnemies("slime", 4);
    }
    else if (number == 2){
        addEnemies("slime", 3);
        addEnemies("goblin", 2);
    }
    else if (number == 3){
        addEnemies("slime", 2);
        addEnemies("goblin", 4);
    }
    else{
        // boss wave: only the boss, in the middle-right
        Enemy* e = EnemyFactory::create("boss", sf::Vector2f{1000.f, 360.f});
        boss = dynamic_cast<Boss*>(e);
        enemies.push_back(e);
    }
}

Wave::~Wave(){
    for (size_t i = 0; i < enemies.size(); i++){
        delete enemies[i];
    }
}

// makes `count` enemies of one type, each at the next spawn point
void Wave::addEnemies(const string& type, int count){
    for (int i = 0; i < count; i++){
        Enemy* e = EnemyFactory::create(type, nextSpawnPoint());
        if (e != nullptr){
            enemies.push_back(e);
        }
    }
}

// goes through the spawn points in order, back to the first after the last one
sf::Vector2f Wave::nextSpawnPoint(){
    sf::Vector2f point = SPAWN_POINTS[spawnIndex % SPAWN_POINT_COUNT];
    spawnIndex++;
    return point;
}

void Wave::setTarget(Character* target){
    for (size_t i = 0; i < enemies.size(); i++){
        enemies[i]->setTarget(target);
    }
}

void Wave::update(float dt){
    for (size_t i = 0; i < enemies.size(); i++){
        if (enemies[i]->isAlive()){
            enemies[i]->update(dt);    // polymorphism: Slime, Goblin or Boss update
        }
    }
}

void Wave::draw(sf::RenderWindow& window){
    for (size_t i = 0; i < enemies.size(); i++){
        if (enemies[i]->isAlive()){
            enemies[i]->draw(window);
        }
    }
}

bool Wave::isCleared() const{
    return aliveCount() == 0;
}

int Wave::aliveCount() const{
    int count = 0;
    for (size_t i = 0; i < enemies.size(); i++){
        if (enemies[i]->isAlive()){
            count++;
        }
    }
    return count;
}

int Wave::getNumber() const{
    return number;
}

bool Wave::isBossWave() const{
    return boss != nullptr;
}

Boss* Wave::getBoss() const{
    return boss;
}

vector<Enemy*>& Wave::getEnemies(){
    return enemies;
}