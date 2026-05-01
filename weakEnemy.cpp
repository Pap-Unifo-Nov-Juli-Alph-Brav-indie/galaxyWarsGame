    #include "weakEnemy.h"
    #include <iostream>

    using namespace std;

    WeakEnemy::WeakEnemy(float startX, float startY) {
       
        damage = 10;
        points = 10;
        speed = 4.0f;
        health = 20;
        maxHealth = 20;

        
        string enemyFiles[3] = {
            "sprites/PNG/Enemies/enemyBlack1.png", 
            "sprites/PNG/Enemies/enemyBlue1.png",  
            "sprites/PNG/Enemies/enemyRed1.png"    
        };

        int type = rand() % 3;

        if (!texture.loadFromFile(enemyFiles[type])) {
            cout << "Error: Texture not found -> " << enemyFiles[type] << endl;
        }
        sprite.setTexture(texture);
        sprite.setPosition(startX, startY);
        sprite.setScale(0.8f, 0.8f);

       
        active = true;
    }

    void WeakEnemy::update(sf::RenderWindow& window) {
     
        Enemy::update(window);

    }