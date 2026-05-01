#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
using namespace std;

class gameOver {
private:
    int selectedItemIndex;
    sf::Font font;
    sf::Text menu[2];
    sf::Text scoreDisplay;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

   
    sf::Text newRecordText;
    bool isNewRecord = false;

public:
    gameOver(float width, float height) {
        if (!backgroundTexture.loadFromFile("sprites/Backgrounds/pauseMenu.png")) {
            cout << "Error loading game over background" << endl;
        }
        backgroundSprite.setTexture(backgroundTexture);

        if (!font.loadFromFile("spaceRabbit.otf")) {
            cout << "Error loading font in gameOver" << endl;
        }

        scoreDisplay.setFont(font);
        scoreDisplay.setCharacterSize(80);
        scoreDisplay.setFillColor(sf::Color::Yellow);
        scoreDisplay.setString("Final Score: 0");
       
        sf::FloatRect scoreRect = scoreDisplay.getLocalBounds();
        scoreDisplay.setOrigin(scoreRect.left + scoreRect.width / 2.0f, scoreRect.top + scoreRect.height / 2.0f);

      
        newRecordText.setFont(font);
        newRecordText.setString("NEW HIGH SCORE!");
        newRecordText.setCharacterSize(90);
        newRecordText.setFillColor(sf::Color::Cyan);
        newRecordText.setOutlineColor(sf::Color::Blue);
        newRecordText.setOutlineThickness(3);
       
        sf::FloatRect nr = newRecordText.getLocalBounds();
        newRecordText.setOrigin(nr.left + nr.width / 2.0f, nr.top + nr.height / 2.0f);

        string options[2] = { "Return to Menu", "Quit Game" };

        for (int i = 0; i < 2; i++) {
            menu[i].setFont(font);
            menu[i].setString(options[i]);
            menu[i].setFillColor(sf::Color::White);
            menu[i].setCharacterSize(70);
            menu[i].setOutlineColor(sf::Color::Black);
            menu[i].setOutlineThickness(2);

            sf::FloatRect textRect = menu[i].getLocalBounds();
            menu[i].setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
        }
        menu[0].setFillColor(sf::Color::Red);
        selectedItemIndex = 0;

        Resize(width, height);
    }

    
    void Resize(float width, float height) {
      
        if (backgroundTexture.getSize().x > 0) {
            backgroundSprite.setScale(width / backgroundTexture.getSize().x, height / backgroundTexture.getSize().y);
        }

        scoreDisplay.setPosition(width / 2.0f, height * 0.25f);

        newRecordText.setPosition(width / 2.0f, height * 0.38f);

       
        for (int i = 0; i < 2; i++) {
            menu[i].setPosition(sf::Vector2f(width / 2.0f, height / 2.0f + (i * 100)));
        }
    }

    void setFinalScore(int score) {
        scoreDisplay.setString("Final Score: " + to_string(score));
        sf::FloatRect scoreRect = scoreDisplay.getLocalBounds();
        scoreDisplay.setOrigin(scoreRect.left + scoreRect.width / 2.0f, scoreRect.top + scoreRect.height / 2.0f);
    }

    void setShowNewRecord(bool value) {
        isNewRecord = value;
    }

    void draw(sf::RenderWindow& window) {
        window.draw(backgroundSprite);
        window.draw(scoreDisplay);

        if (isNewRecord) {
            window.draw(newRecordText);
        }

        for (int i = 0; i < 2; i++) window.draw(menu[i]);
    }

    void MoveUp() {
        if (selectedItemIndex - 1 >= 0) {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex--;
            menu[selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    void MoveDown() {
        if (selectedItemIndex + 1 < 2) {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex++;
            menu[selectedItemIndex].setFillColor(sf::Color::Red);
        }
    }

    int GetPressedItem() {
        return selectedItemIndex;
    }
};