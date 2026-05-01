#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "enemy.h"
class Asteroid : public Enemy {
public:
    Asteroid(float startX, float startY);
    void update(sf::RenderWindow& window) override; 
};
