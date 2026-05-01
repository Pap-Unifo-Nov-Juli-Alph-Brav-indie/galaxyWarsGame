#include "medEnemy.h"
#include <iostream>

using namespace std;

medEnemy::medEnemy(float startX, float startY) {
    damage = 10;
    points = 30;

    string enemyFiles[3] = {
        "sprites/PNG/Enemies/enemyBlack2.png", // Index 0
        "sprites/PNG/Enemies/enemyBlue2.png",  // Index 1
        "sprites/PNG/Enemies/enemyRed2.png"    // Index 2
    };

    int type = rand() % 3;

    if (!texture.loadFromFile(enemyFiles[type])) {
        cout << "Error: Texture not found -> " << enemyFiles[type] << endl;
    }

    sprite.setTexture(texture);
    sprite.setPosition(startX, startY);

    speed = 7.0f;
    health = 30;
    maxHealth = 30;

    sprite.setScale(0.8f, 0.8f);
    active = true; 
}


void medEnemy::update(sf::RenderWindow& window) {
    
    Enemy::update(window);
}