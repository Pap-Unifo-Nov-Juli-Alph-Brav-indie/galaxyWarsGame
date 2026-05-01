#pragma once
#include <SFML/Graphics.hpp>
#include "enemy.h"

class medEnemy : public Enemy {
public:
    medEnemy(float startX, float startY);

   
    virtual void update(sf::RenderWindow& window) override;
};