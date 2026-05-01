#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
using namespace std;

class PauseMenu {
private:
    int selectedItemIndex;
    sf::Font font;
    sf::Text menu[3];
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

public:
    PauseMenu(float width, float height) {

        if (!backgroundTexture.loadFromFile("sprites/Backgrounds/pauseMenu.png")) {
            cout << "Not able to load pause Menu background" << endl;
        }
        backgroundSprite.setTexture(backgroundTexture);

        
        if (backgroundTexture.getSize().x > 0) {
            backgroundSprite.setScale(width / backgroundTexture.getSize().x, height / backgroundTexture.getSize().y);
        }

        font.loadFromFile("spaceRabbit.otf");

        string options[3] = { "Resume", "Restart", "Quit to Selection" };

        for (int i = 0; i < 3; i++) {
            menu[i].setFont(font);
            menu[i].setString(options[i]);
            menu[i].setFillColor(sf::Color::White);
            menu[i].setCharacterSize(100);
            menu[i].setOutlineColor(sf::Color::Black);
            menu[i].setOutlineThickness(2);
        }
        menu[0].setFillColor(sf::Color::Red);
        selectedItemIndex = 0;

        Resize(width, height);
    }

    void Resize(float width, float height) {
        if (backgroundTexture.getSize().x > 0) {
            backgroundSprite.setScale(width / backgroundTexture.getSize().x, height / backgroundTexture.getSize().y);
        }

        for (int i = 0; i < 3; i++) {
            sf::FloatRect textRect = menu[i].getLocalBounds();
            menu[i].setOrigin(textRect.left + textRect.width / 2.0f,
                textRect.top + textRect.height / 2.0f);
            menu[i].setPosition(sf::Vector2f(width / 2.0f, height / (3 + 1) * (i + 1)));
        }
    }

    void draw(sf::RenderWindow& window) {
        if (backgroundTexture.getSize().x > 0) {
            window.draw(backgroundSprite);
        }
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

