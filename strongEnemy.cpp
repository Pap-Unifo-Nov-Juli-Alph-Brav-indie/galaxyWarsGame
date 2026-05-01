#include "strongEnemy.h"
#include <cmath> 
#include <iostream>

using namespace std;

strongEnemy::strongEnemy(float startX, float startY) {
    damage = 20; 
    points = 50;

    string enemyFiles[3] = {
        "sprites/PNG/Enemies/enemyBlack4.png",
        "sprites/PNG/Enemies/enemyBlue4.png",
        "sprites/PNG/Enemies/enemyRed4.png"
    };

    int type = rand() % 3;

    if (!texture.loadFromFile(enemyFiles[type])) {
        cout << "Error: Texture not found -> " << enemyFiles[type] << endl;
    }
    sprite.setTexture(texture);
    sprite.setPosition(startX, startY);

    speed = 4.0f;
    health = 40;
    maxHealth = 40;
    active = true;

    sprite.setScale(0.9f, 0.9f);
}

void strongEnemy::update(sf::RenderWindow& window) {
    
    sprite.move(sin(sprite.getPosition().y * 0.05f) * 3.0f, speed);

    
    if (sprite.getPosition().y > window.getSize().y + 50) {
        active = false;
    }
}