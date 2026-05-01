#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
using namespace std; 


class LevelMenu {
private:
    int selectedItemIndex;
    sf::Font font;
   
    sf::Text menu[4];
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

public:
    LevelMenu(float width, float height) {
   
        if (!backgroundTexture.loadFromFile("sprites/Backgrounds/subMenu.png")) {
            cout << "Error loading level menu background" << endl;
        }
        backgroundSprite.setTexture(backgroundTexture);

        if (backgroundTexture.getSize().x > 0) {
            backgroundSprite.setScale(width / backgroundTexture.getSize().x, height / backgroundTexture.getSize().y);
        }

        if (!font.loadFromFile("spaceRabbit.otf")) {
            cout << "Error loading font" << endl;
        }

        string options[4] = { "Level 1", "Level 2", "Level 3", "Back" };

        for (int i = 0; i < 4; i++) {
            menu[i].setFont(font);
            menu[i].setString(options[i]);
            menu[i].setFillColor(sf::Color::White);
            menu[i].setCharacterSize(100);
        }
        menu[0].setFillColor(sf::Color::Red); 
        selectedItemIndex = 0;

        Resize(width, height);
    }

    void Resize(float width, float height) {
       
        if (backgroundTexture.getSize().x > 0) {
            backgroundSprite.setScale(width / backgroundTexture.getSize().x, height / backgroundTexture.getSize().y);
        }

        
        for (int i = 0; i < 4; i++) {
            sf::FloatRect textRect = menu[i].getLocalBounds();
            menu[i].setOrigin(textRect.left + textRect.width / 2.0f,
                textRect.top + textRect.height / 2.0f);
            
            menu[i].setPosition(sf::Vector2f(width / 2.0f, height / (4 + 1) * (i + 1)));
        }
    }

     void draw(sf::RenderWindow& window) {
        window.draw(backgroundSprite);
        for (int i = 0; i < 4; i++) {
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
        if (selectedItemIndex + 1 < 4) { 
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex++;
            menu[selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    int GetPressedItem() {
        return selectedItemIndex;
    }
};