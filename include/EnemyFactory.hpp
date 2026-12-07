#pragma once
#include <string>
#include <SFML/Graphics.hpp>

class Enemy;
class EnemyFactory {
    public:
        static Enemy* create(const std::string& type, sf::Vector2f position);
};