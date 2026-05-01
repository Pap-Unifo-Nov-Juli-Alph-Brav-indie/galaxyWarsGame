// BossEnemy.cpp
#include "BossEnemy.h"
#include <iostream>

using namespace std;

BossEnemy::BossEnemy(float startX, float startY) : Enemy(startX, startY) {
   
    if (!texture.loadFromFile("sprites/PNG/boss2.png")) {
        cerr << "Error loading Boss texture!" << endl;
    }
    sprite.setTexture(texture);
    sprite.setScale(1.5f, 1.5f);

    // 2. Set Stats
    health = 2000;
    maxHealth = 2000;
    points = 5000;
    damage = 100;
    speed = 3.0f;

  
    movingRight = true;
    movingDown = true; 

    
    shootCooldown = 1.0f;

    healthBarBackground.setFillColor(sf::Color(100, 0, 0));
    healthBarForeground.setFillColor(sf::Color::Green);
}

void BossEnemy::update(sf::RenderWindow& window) {

    
    if (movingRight) {
        sprite.move(speed, 0);
        // Check right boundary
        if (sprite.getPosition().x + sprite.getGlobalBounds().width > window.getSize().x) {
            movingRight = false;
        }
    }
    else {
        sprite.move(-speed, 0);
        // Check left boundary
        if (sprite.getPosition().x < 0) {
            movingRight = true;
        }
    }

    
    float verticalSpeed = 1.5f;

    if (movingDown) {
        sprite.move(0, verticalSpeed);
        if (sprite.getPosition().y > 450) {
            movingDown = false;
        }
    }
    else {
        sprite.move(0, -verticalSpeed);
        if (sprite.getPosition().y < 50) {
            movingDown = true;
        }
    }

    const float windowW = static_cast<float>(window.getSize().x);
    const float windowH = static_cast<float>(window.getSize().y);


    float barWidth = windowW * 0.25f;             
    float barHeight = windowH * 0.03f;              

  
    float minBarWidth = 120.0f;
    float maxBarWidth = windowW - 40.0f;
    if (barWidth < minBarWidth) {
        barWidth = minBarWidth;
    }
    else if (barWidth > maxBarWidth) {
        barWidth = maxBarWidth;
    }

    float minBarHeight = 8.0f;
    float maxBarHeight = 40.0f;
    if (barHeight < minBarHeight) {
        barHeight = minBarHeight;
    }
    else if (barHeight > maxBarHeight) {
        barHeight = maxBarHeight;
    }

    float computedTop = windowH * 0.03f;
    float barPosY = computedTop;
    if (barPosY < 10.0f) {
        barPosY = 10.0f;
    }

    float barPosX = (windowW - barWidth) / 2.0f;

    healthBarBackground.setSize(sf::Vector2f(barWidth, barHeight));
    healthBarBackground.setPosition(barPosX, barPosY);

    healthBarBackground.setFillColor(sf::Color(100, 0, 0));

    
    float healthPercentage = 0.0f;
    if (maxHealth > 0) {
        healthPercentage = static_cast<float>(health) / static_cast<float>(maxHealth);
    }

    if (healthPercentage < 0.0f) {
        healthPercentage = 0.0f;
    }
    if (healthPercentage > 1.0f) {
        healthPercentage = 1.0f;
    }

    healthBarForeground.setSize(sf::Vector2f(barWidth * healthPercentage, barHeight));
    healthBarForeground.setPosition(barPosX, barPosY);
    healthBarForeground.setFillColor(sf::Color::Green);
}

bool BossEnemy::shouldShoot() {
    if (shootClock.getElapsedTime().asSeconds() > shootCooldown) {
        shootClock.restart();
        return true;
    }
    return false;
}

void BossEnemy::drawHealthBar(sf::RenderWindow& window) {
    window.draw(healthBarBackground);
    window.draw(healthBarForeground);
}
