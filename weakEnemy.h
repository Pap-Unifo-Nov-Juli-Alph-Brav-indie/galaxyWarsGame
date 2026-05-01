#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "enemy.h"
using namespace std;


class WeakEnemy : public Enemy {
public:
    WeakEnemy(float startX, float startY);

    virtual void update(sf::RenderWindow& window) override;
};