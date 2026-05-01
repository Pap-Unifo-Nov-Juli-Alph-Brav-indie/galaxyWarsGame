#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include "gameObject.h"

class Bullet : public GameObject {
private:
    float speed;

public:
    Bullet(float startX, float startY);
    void draw(sf::RenderWindow& window) override;

    
    void update(sf::RenderWindow& window) override;
};