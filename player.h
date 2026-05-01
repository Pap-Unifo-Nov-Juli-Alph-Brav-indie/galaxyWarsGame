#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>

#include "spaceship.h"
#include "PowerUp.h" 

class Player : public SpaceShip {
private:
    
    bool isShieldActive;
    bool isDoubleFireActive;
    bool isRapidFireActive;

  
    sf::Clock powerUpTimer;
    float powerUpDuration;

   
    sf::Texture shieldTexture;
    sf::Sprite shieldSprite;
    sf::CircleShape fireEffect;

public:
    Player(float startX, float startY);

    void update(sf::RenderWindow& window) override;

    
    void draw(sf::RenderWindow& window) override;

   
    void updatePowerUps();
    void operator+(const PowerUp& p);


    bool hasShield();
    bool hasDoubleFire();
    bool hasRapidFire();
};