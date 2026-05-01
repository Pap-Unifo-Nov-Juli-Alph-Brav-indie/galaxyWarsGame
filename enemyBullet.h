#pragma once
#include <SFML/Graphics.hpp>

class EnemyBullet {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    float speed;

public:
   
    EnemyBullet(float startX, float startY);

    void update();
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds();
    float getY();
};