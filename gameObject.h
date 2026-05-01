#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>

using namespace std;

class GameObject {
protected:
    sf::Sprite sprite;
    sf::Texture texture;
    bool active;

public:
    GameObject() { active = true; }
    virtual ~GameObject() {} 

  
    virtual void update(sf::RenderWindow& window) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

    void setPosition(float x, float y) 
    {
        sprite.setPosition(x, y);
    }
    sf::Vector2f getPosition() { return sprite.getPosition(); }
    sf::FloatRect getBounds() { return sprite.getGlobalBounds(); }

    bool isActive() { return active; }
    void destroy() { active = false; }
    sf::Sprite& getSprite() { return sprite; }
};