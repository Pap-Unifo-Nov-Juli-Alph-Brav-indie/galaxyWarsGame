#pragma once
#include <SFML/Graphics.hpp>

enum PowerType { sheild = 0, doubleFire = 1, rapidFire = 2 };

class PowerUp {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    int type;
    float speed;

public:
    
    PowerUp(float startX, float startY, int powerType);

    
    void update();
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds();
    int getType() const;
    float getY();
};