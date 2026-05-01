#pragma once
#include "enemy.h"
#include <SFML/Graphics.hpp>

class BossEnemy : public Enemy {
private:
    bool movingRight;
    bool movingDown; 

    int maxHealth;

    
    sf::RectangleShape healthBarBackground;
    sf::RectangleShape healthBarForeground;

    sf::Clock shootClock;
    float shootCooldown;

public:
   
    BossEnemy(float startX, float startY);

    
    void update(sf::RenderWindow& window) override;

    bool shouldShoot();

    
    void drawHealthBar(sf::RenderWindow& window);
};