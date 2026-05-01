#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include <SFML/Audio.hpp>
using namespace std;
class MainMenu {
private:
    int selectedItemIndex;
    sf::Font font;
    sf::Text menu[3];

    sf::Texture mMenuBack;
    sf::Sprite mMenuSprite;

public:
    MainMenu() {};

    MainMenu(float width, float height) {
     
        if (!mMenuBack.loadFromFile("sprites/Backgrounds/menuBack.png")) {
            cout << "Error: Could not load menu background image" << endl;
        }

        mMenuSprite.setTexture(mMenuBack);

       
        if (!font.loadFromFile("spaceRabbit.otf")) {
            cout << "Error loading font" << endl;
        }

        string options[3] = { "Start Game", "View High Score", "Exit" };

        for (int i = 0; i < 3; i++) {
            menu[i].setFont(font);
            menu[i].setString(options[i]);
            menu[i].setFillColor(sf::Color::White);
            menu[i].setCharacterSize(120); 
        }
        menu[0].setFillColor(sf::Color::Red); 
        selectedItemIndex = 0;

       
        Resize(width, height);
    }

    void Resize(float width, float height) {
        
        sf::Vector2u textureSize = mMenuBack.getSize();
        if (textureSize.x > 0) {
            float scaleX = width / textureSize.x;
            float scaleY = height / textureSize.y;
            mMenuSprite.setScale(scaleX, scaleY);
        }

        for (int i = 0; i < 3; i++) {
            sf::FloatRect textRect = menu[i].getLocalBounds();
            menu[i].setOrigin(textRect.left + textRect.width / 2.0f,
                textRect.top + textRect.height / 2.0f);
            menu[i].setPosition(sf::Vector2f(width / 2.0f, height / (3 + 1) * (i + 1)));
        }
    }

    void draw(sf::RenderWindow& window) {
       
        window.draw(mMenuSprite);
     
        for (int i = 0; i < 3; i++) {
            window.draw(menu[i]);
        }
    }

    void MoveUp() {
        if (selectedItemIndex - 1 >= 0) {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex--;
            menu[selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    void MoveDown() {
        if (selectedItemIndex + 1 < 3) {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex++;
            menu[selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    int GetPressedItem() {
        return selectedItemIndex;
    }
};