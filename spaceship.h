#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "GameObject.h"


class SpaceShip : public GameObject {
protected:
    int health;
    int maxHealth;
    float speed;

public:
    SpaceShip() {
        health = 100;
        maxHealth = 100;
        speed = 10.0f;
    }
    virtual ~SpaceShip() {}
     
    
    virtual void draw(sf::RenderWindow& window) override {
        if (active) {
            window.draw(sprite);
        }
    }
    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }
    int getHealth() { return health; }
    void resetHealth() {
        health = 100;   
        active = true;  
    }

    virtual void update( sf::RenderWindow& window) = 0;
};
