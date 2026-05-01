#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "spaceship.h"

class Enemy : public SpaceShip {
protected:
    int damage;
    int points;
public:
    
    Enemy() {
        active = true;
        speed = 3.0f;
    }

 
    Enemy(float startX, float startY);

    
    virtual ~Enemy() {}

    virtual void update(sf::RenderWindow& window);

    
    bool isActive() { return active; }

    sf::Sprite& getSprite() {
        return sprite; 
    }

    virtual int getDamage() { 
        return damage;
    }

    virtual int getPoints() {
        return points;
    }
};