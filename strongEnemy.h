#pragma once
#include <SFML/Graphics.hpp>
#include "enemy.h"

class strongEnemy : public Enemy {
public:
    strongEnemy(float startX, float startY);

    virtual void update(sf::RenderWindow& window) override;
};