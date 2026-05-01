#include "EnemyBullet.h"
#include <iostream>

using namespace std;

EnemyBullet::EnemyBullet(float startX, float startY) {
    if (!texture.loadFromFile("sprites/PNG/Lasers/laserRed12.png")) {
        cerr << "Error loading enemy bullet texture!" << endl;
    }

    sprite.setTexture(texture);

  
  
    sf::Vector2u size = texture.getSize();
    sprite.setOrigin(size.x / 2.0f, size.y / 2.0f);
    

    sprite.setPosition(startX, startY);
    sprite.setRotation(180); 
    sprite.setScale(1.0f, 1.0f);

    speed = 7.0f;
}

void EnemyBullet::update() {
    sprite.move(0, speed); // Move DOWN
}

void EnemyBullet::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect EnemyBullet::getBounds() {
    return sprite.getGlobalBounds();
}

float EnemyBullet::getY() {
    return sprite.getPosition().y;
}