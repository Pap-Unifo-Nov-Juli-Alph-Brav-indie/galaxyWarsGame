#pragma once
#include <SFML/Graphics.hpp>
#include "highScore.h" 

class HighScoreScreen {
private:
    sf::Font font;
    sf::Text titleText;
    sf::Text scoreTexts[10]; 
    sf::Text backText;
    sf::Texture bgTexture;
    sf::Sprite bgSprite;
    HighScoreManager manager;

public:
    HighScoreScreen(float width, float height) {
        if (!font.loadFromFile("spaceRabbit.otf")) {
           
        }

        // Load Texture
        if (!bgTexture.loadFromFile("sprites/Backgrounds/pauseMenu.png")) {
          
        }
        bgSprite.setTexture(bgTexture);

    
        titleText.setFont(font);
        titleText.setString("TOP COMMANDERS");
        titleText.setCharacterSize(100);
        titleText.setFillColor(sf::Color::Cyan);

        for (int i = 0; i < 10; i++) {
            scoreTexts[i].setFont(font);
            scoreTexts[i].setCharacterSize(50);
            scoreTexts[i].setFillColor(sf::Color::White);
        }

        backText.setFont(font);
        backText.setString("Press ESC to Return");
        backText.setCharacterSize(40);
        backText.setFillColor(sf::Color::Red);

      
        Resize(width, height);
    }

    
    void Resize(float width, float height) {
        
        if (bgTexture.getSize().x > 0) {
            bgSprite.setScale(width / bgTexture.getSize().x, height / bgTexture.getSize().y);
        }

        
        sf::FloatRect tr = titleText.getLocalBounds();
        titleText.setOrigin(tr.left + tr.width / 2.0f, tr.top + tr.height / 2.0f);
        titleText.setPosition(width / 2.0f, height * 0.1f);

      
        float startY = height * 0.25f;
        float spacing = height * 0.06f;

        for (int i = 0; i < 10; i++) {
            scoreTexts[i].setPosition(width / 2.0f - 200, startY + (i * spacing));
        }

        
        backText.setPosition(50, height - 80);
    }

    
    void refreshScores() {
        ScoreEntry entries[10];
        int count = manager.getScores(entries, 10);

        for (int i = 0; i < 10; i++) {
            if (i < count) {
                string line = to_string(i + 1) + ". " + entries[i].name + " ...... " + to_string(entries[i].score);
                scoreTexts[i].setString(line);
            }
            else {
                scoreTexts[i].setString("---");
            }
        }
    }

    void draw(sf::RenderWindow& window) {
        window.draw(bgSprite);
        window.draw(titleText);
        for (int i = 0; i < 10; i++) {
            window.draw(scoreTexts[i]);
        }
        window.draw(backText);
    }
};