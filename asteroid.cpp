#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "asteroid.h"

using namespace std;

Asteroid::Asteroid(float startX, float startY) {
    

    string meteorImages[6] = {
        "sprites/PNG/Meteors/meteorBrown_big2.png",    // Type 0: Big Brown
        "sprites/PNG/Meteors/meteorBrown_med1.png",    // Type 1: Med Brown
        "sprites/PNG/Meteors/meteorBrown_small1.png",  // Type 2: Small Brown
        "sprites/PNG/Meteors/meteorGrey_big1.png",     // Type 3: Big Grey
        "sprites/PNG/Meteors/meteorGrey_med2.png",     // Type 4: Med Grey
        "sprites/PNG/Meteors/meteorGrey_small1.png"    // Type 5: Small Grey
    };

    
    int type = rand() % 6;

    // 3. Load Texture
    if (!texture.loadFromFile(meteorImages[type])) {
        cout << "Error loading asteroid texture: " << meteorImages[type] << endl;
    }
    sprite.setTexture(texture);
    sprite.setPosition(startX, startY);
    sprite.setOrigin(texture.getSize().x / 2.0f, texture.getSize().y / 2.0f);

    // 4. Set Attributes based on Type
    switch (type) {
    case 0: // Big Brown 
        speed = 2.5f;
        health = 40;
        damage = 20;
        points = 50;
        sprite.setScale(1.2f, 1.2f);
        break;

    case 1: // Medium Brown 
        speed = 5.0f;
        health = 40;
        damage = 12;
        points = 20;
        sprite.setScale(1.0f, 1.0f);
        break;

    case 2: // Small Brown
        speed = 8.0f;
        health = 10;
        damage = 7;
        points = 10; 
        sprite.setScale(1.0f, 1.0f);
        break;

    case 3: // Big Grey 
        speed = 2.0f;
        health = 50;
        damage = 20;
        points = 50;
        sprite.setScale(1.3f, 1.3f);
        break;

    case 4: // Medium Grey
        speed = 6.0f;
        health = 20;
        damage = 14;
        points = 20;
        sprite.setScale(0.9f, 0.9f);
        break;

    case 5: // Small Grey 
        speed = 10.0f;
        health = 10;
        damage = 5; 
        points = 10;
        sprite.setScale(0.8f, 0.8f);
        break;
    }

    maxHealth = health;
    active = true;
}

void Asteroid::update(sf::RenderWindow& window) {
    sprite.move(0, speed);

    
    if (speed > 6.0f)
        sprite.rotate(4.0f);
    else
        sprite.rotate(1.5f);

    // Boundary Check
    if (sprite.getPosition().y > window.getSize().y + 50) {
        active = false;
    }
}