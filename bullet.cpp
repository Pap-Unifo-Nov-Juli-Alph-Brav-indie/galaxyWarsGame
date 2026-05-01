    #include <SFML/Graphics.hpp>
    #include <iostream>
    #include <string>
    #include <cmath>
    #include <cstring>
    #include "Bullet.h"
    using namespace std;

    Bullet::Bullet(float startX, float startY) {

        if (!texture.loadFromFile("sprites/PNG/Lasers/laserBlue10.png")) {
            std::cout << "Error: Bullet texture not found" << std::endl;
        }
        sprite.setTexture(texture);
        sprite.setPosition(startX, startY);

        speed = 15.0f;
        active = true;

        sprite.setScale(1.0f, 1.0f);
    }

  
    void Bullet::draw(sf::RenderWindow& window) {
        if (active) {
            window.draw(sprite);
        }
    }

    void Bullet::update(sf::RenderWindow& window) {
        sprite.move(0, -speed);
        if (sprite.getPosition().y < -50) {
            active = false;
        }
    }