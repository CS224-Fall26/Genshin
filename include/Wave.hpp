#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

class Enemy;
class Boss;
class Character;

// one wave of enemies
// wave 1: 4 slimes
// wave 2: 3 slimes + 2 goblins
// wave 3: 2 slimes + 4 goblins
// wave 4: only the boss
//
// composition: the wave OWNS its enemies. it creates them when it starts
// and deletes them in its destructor
class Wave {
    private:
        int number;                     // which wave this is (1 to 4)
        std::vector<Enemy*> enemies;    // every enemy in this wave
        Boss* boss;                     // points to the boss inside enemies, nullptr if no boss
        int spawnIndex;                 // which spawn point the next enemy uses

        void addEnemies(const std::string& type, int count);
        sf::Vector2f nextSpawnPoint();

    public:
        static const int TOTAL_WAVES = 4;

        Wave(int number);
        ~Wave();

        // a wave owns raw pointers, so copying it would delete the enemies twice
        Wave(const Wave&) = delete;
        Wave& operator=(const Wave&) = delete;

        void setTarget(Character* target);   // all enemies chase this character
        void update(float dt);
        void draw(sf::RenderWindow& window);

        bool isCleared() const;              // true when every enemy is dead
        int aliveCount() const;
        int getNumber() const;
        bool isBossWave() const;
        Boss* getBoss() const;
        std::vector<Enemy*>& getEnemies();   // skills need the list
};