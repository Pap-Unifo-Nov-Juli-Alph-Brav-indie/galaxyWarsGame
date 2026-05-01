#include "PowerUp.h"
#include <iostream>

using namespace std;

PowerUp::PowerUp(float startX, float startY, int powerType) {
    type = powerType;
    speed = 3.0f; 

    bool success = false;

    if (type == sheild) {
        success = texture.loadFromFile("sprites/PNG/Power-ups/shield_gold.png");
    }
    else if (type == doubleFire) {
        success = texture.loadFromFile("sprites/PNG/Power-ups/pill_red.png");
    }
    else if (type == rapidFire) {
        success = texture.loadFromFile("sprites/PNG/Power-ups/powerupRed_bolt.png");
    }

    
    if (!success) {
        cout << "Failed to load  PowerUp  " << type << endl;
    }

    sprite.setTexture(texture);
    sprite.setPosition(startX, startY);
    sprite.setScale(0.5f, 0.5f); // Make them smaller
}

void PowerUp::update() {
    sprite.move(0, speed); // Move down
}

void PowerUp::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect PowerUp::getBounds() {
    return sprite.getGlobalBounds();
}

int PowerUp::getType() const {
    return type;
}

float PowerUp::getY() {
    return sprite.getPosition().y;
}