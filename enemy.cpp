#include "enemy.h"
using namespace std;

Enemy::Enemy(float startX, float startY) {
    speed = 3.0f;
    active = true;
    damage = 10;
    points = 10;
    // Set position immediately
    sprite.setPosition(startX, startY);
}


void Enemy::update(sf::RenderWindow& window) {
    sprite.move(0, speed); // Move straight down

    if (sprite.getPosition().y > window.getSize().y + 50) {
        active = false;
    }
}