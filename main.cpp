#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include <fstream>
#include <SFML/Audio.hpp>

#include "player.h"
#include "gameObject.h"
#include "enemy.h"
#include "spaceship.h"
#include "bullet.h"
#include "weakEnemy.h"
#include "medEnemy.h" 
#include "strongEnemy.h"
#include "asteroid.h"
#include "mainMenu.h"
#include "levelMenu.h"
#include "pauseMenu.h"
#include "gameOver.h"
#include "highScore.h"
#include "hsScreen.h"
#include "bossEnemy.h"   
#include "enemyBullet.h" 
#include "powerUp.h"

using namespace std;

void fitSpriteToWindow(sf::Sprite& sprite, const sf::RenderWindow& window) {
    sf::Vector2f windowSize = sf::Vector2f(window.getSize());
    if (sprite.getTexture() && sprite.getTexture()->getSize().x > 0) {
        sf::Vector2f textureSize = sf::Vector2f(sprite.getTexture()->getSize());
        sprite.setScale(windowSize.x / textureSize.x, windowSize.y / textureSize.y);
    }
}

inline void centerText(sf::Text& text, const sf::RenderWindow& window, float yOffset) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
        textRect.top + textRect.height / 2.0f);
    text.setPosition(sf::Vector2f(window.getSize().x / 2.0f, (window.getSize().y / 2.0f) + yOffset));
}

// --- MAIN ---
int main() {
    srand(time(0));
    sf::RenderWindow window(sf::VideoMode(1400, 1400), "GALAXY WARS GAME", sf::Style::Default);
    window.setFramerateLimit(60);

    // Game State: 0 = Intro, 1 = Menu, 2 = LevelSelect, 3 = Game, 4 = Pause, 5 = Name, 6 = GameOver, 7 = HighScore, 8 = Win
    int gameState = 0;
    int currentLevel = 1;

    // --- BOSS VARIABLES ---
    bool bossActive = false;
    bool bossDefeated = false;

    // 1. SETUP INTRO
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("sprites/Backgrounds/startBack.png")) {
        cout << "Error: Could not load start background" << endl;
    }

    sf::Sprite backgroundSprite;
    backgroundSprite.setTexture(backgroundTexture);
    if (backgroundTexture.getSize().x > 0) {
        fitSpriteToWindow(backgroundSprite, window);
    }

    sf::Texture gameTexture;
    if (!gameTexture.loadFromFile("sprites/Backgrounds/blue.png")) {
        cout << "Error: Could not load game background" << endl;
    }
    sf::Texture winTexture;

    if (!winTexture.loadFromFile("sprites/Backgrounds/pauseMenu.png")) {
        cout << "Error: Could not load win background" << endl;
    }

    sf::Sprite winSprite;
    winSprite.setTexture(winTexture);

    if (winTexture.getSize().x > 0) {
        fitSpriteToWindow(winSprite, window);
    }

    sf::Sprite gameSprite;
    gameSprite.setTexture(gameTexture);
    if (gameTexture.getSize().x > 0) {
        fitSpriteToWindow(gameSprite, window);
    }

    sf::Font font;
    if (!font.loadFromFile("spaceRabbit.otf")) {
        cout << "Error: Could not load spaceRabbit.otf" << endl;
        return -1;
    }


    // WIN TEXT 
    sf::Text winText;
    winText.setFont(font);
    winText.setString("MISSION COMPLETED!\n    GALAXY SAVED\n\nPress Enter to Menu");
    winText.setCharacterSize(80);
    winText.setFillColor(sf::Color::Green);
    centerText(winText, window, 0);

    sf::Clock gameClock;
    float totalTime = 0.0f;

    sf::SoundBuffer shootBuffer;
    if (!shootBuffer.loadFromFile("sprites/Bonus/sfx_laser1.ogg")) {
        cout << "Error loading shooting sound!" << endl;
    }
    sf::Sound shootSound;
    shootSound.setBuffer(shootBuffer);
    shootSound.setVolume(50);
    shootSound.setPitch(1.0f);

    sf::SoundBuffer explosionBuffer;
    if (!explosionBuffer.loadFromFile("sprites/Bonus/sfx_lose.ogg")) {
        cout << "Error loading explosion sound!" << endl;
    }
    sf::Sound explosionSound;
    explosionSound.setBuffer(explosionBuffer);
    explosionSound.setVolume(50);

    sf::Text timeText;
    timeText.setFont(font);
    timeText.setCharacterSize(40);
    timeText.setFillColor(sf::Color::Red);
    timeText.setPosition(20, 110);
    timeText.setString("Time: 00:00");

    sf::Text healthText;
    healthText.setFont(font);
    healthText.setCharacterSize(50);
    healthText.setFillColor(sf::Color::Red);
    healthText.setPosition(20, 20);
    healthText.setString("Health: 100");

    int score = 0;
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(50);
    scoreText.setFillColor(sf::Color::Red);
    scoreText.setPosition(20, 65);
    scoreText.setString("Score: 0");

    sf::Text startGameText;
    startGameText.setFont(font);
    startGameText.setString("GALAXY WARS");
    startGameText.setCharacterSize(170);
    startGameText.setFillColor(sf::Color::Red);
    startGameText.setOutlineColor(sf::Color::Black);
    startGameText.setOutlineThickness(3);

    sf::Text pressEnter;
    pressEnter.setFont(font);
    pressEnter.setString("Press Enter to play...");
    pressEnter.setCharacterSize(40);
    pressEnter.setFillColor(sf::Color::Green);
    pressEnter.setOutlineColor(sf::Color::Black);
    pressEnter.setOutlineThickness(2);

    centerText(startGameText, window, -50.f);
    centerText(pressEnter, window, 70.f);

    // SETUP MENU 
    MainMenu mMenu(window.getSize().x, window.getSize().y);
    LevelMenu sMenu(window.getSize().x, window.getSize().y);
    PauseMenu pMenu(window.getSize().x, window.getSize().y);
    gameOver gameOverScreen(window.getSize().x, window.getSize().y);
    HighScoreManager scoreManager;
    HighScoreScreen hsScreen(window.getSize().x, window.getSize().y);

    //  PLAYER NAME VARIABLES 
    std::string playerName = "";
    sf::Text playerNameText;
    playerNameText.setFont(font);
    playerNameText.setCharacterSize(50);
    playerNameText.setFillColor(sf::Color::Yellow);
    playerNameText.setPosition(400, 500);

    sf::Text enterNamePrompt;
    enterNamePrompt.setFont(font);
    enterNamePrompt.setString("Enter Your Name:");
    enterNamePrompt.setCharacterSize(80);
    enterNamePrompt.setFillColor(sf::Color::Red);
    enterNamePrompt.setPosition(300, 400);

    ///player and enemies 
    const int maxEnemies = 20;
    Enemy** enemies = new Enemy * [maxEnemies];
    int activeEnemies = 0;

    sf::Clock spawnClock;
    float spawnTimer = 0.0f;

    Player player(700, 900);

    const int maxPowerUps = 5;
    PowerUp** powerUps = new PowerUp * [maxPowerUps];
    int activePowerUps = 0;

    const int maxBullets = 50;
    Bullet** bullets = new Bullet * [maxBullets];
    int activeBullets = 0;

    
    const int maxEnemyBullets = 50;
    EnemyBullet** enemyBullets = new EnemyBullet * [maxEnemyBullets];
    int activeEnemyBullets = 0;
 
    sf::Clock shootClock;
    float shootCooldown = 0.2f;

    //  LOOP 
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0.f, 0.f, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));

                if (backgroundTexture.getSize().x > 0) {
                    fitSpriteToWindow(backgroundSprite, window);
                }
                 
                centerText(startGameText, window, -50.f);
                centerText(pressEnter, window, 70.f);
                if (gameTexture.getSize().x > 0) {
                    fitSpriteToWindow(gameSprite, window);
                }

                if (winTexture.getSize().x > 0) {
                    fitSpriteToWindow(winSprite, window);
                }

                mMenu.Resize(event.size.width, event.size.height);
                sMenu.Resize(event.size.width, event.size.height);
                pMenu.Resize(event.size.width, event.size.height);
                hsScreen.Resize(event.size.width, event.size.height);
                gameOverScreen.Resize(event.size.width, event.size.height);
            }
            if (gameState == 5 && event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8) { 
                    if (!playerName.empty()) playerName.pop_back();
                }
                else if
                    (event.text.unicode == 13) 
                {
                } 
                else if (event.text.unicode < 128) { 
                    if (playerName.length() < 15) {
                        playerName += static_cast<char>(event.text.unicode);
                    }
                }
                playerNameText.setString(playerName);
                sf::FloatRect textRect = playerNameText.getLocalBounds();
                playerNameText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
                playerNameText.setPosition(window.getSize().x / 2.0f, window.getSize().y / 2.0f);
            }

            if (event.type == sf::Event::KeyReleased) {
                // STATE 0: INTRO
                if (gameState == 0) {
                    if (event.key.code == sf::Keyboard::Enter) gameState = 1;
                }
                // STATE 5: ENTER NAME
                else if (gameState == 5) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        if (!playerName.empty()) {
                            cout << "Name set to: " << playerName << endl;
                            gameState = 2; // Level Selection
                        }
                    }
                }
                // STATE 1: MENU
                else if (gameState == 1) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                        mMenu.MoveUp(); 
                    }
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                        mMenu.MoveDown();
                    }
                    if (event.key.code == sf::Keyboard::Return) {
                        int x = mMenu.GetPressedItem();
                        if (x == 0) { // Start Game
                            cout << "Start Game!" << endl;
                            playerName = "";
                            playerNameText.setString("");
                            gameState = 5;
                        }
                        if (x == 1) { // High Scores
                            cout << "High Scores!" << endl;
                            hsScreen.refreshScores();
                            gameState = 7;
                        }
                        if (x == 2) window.close();
                    }
                }
                // STATE 2: LEVEL SELECT
                else if (gameState == 2) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                        sMenu.MoveUp();
                    }
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                        sMenu.MoveDown();
                    }
                    if (event.key.code == sf::Keyboard::Return) {
                        int x = sMenu.GetPressedItem();
                        string bgFile = "";

                        if (x == 0) { // Level 1
                            cout << "Level 1 Start" << endl;
                            currentLevel = 1;
                            bgFile = "sprites/Backgrounds/blue.png";
                            gameState = 3;
                            totalTime = 0.0f;
                            gameClock.restart();
                        }
                        if (x == 1) { // Level 2
                            cout << "Level 2 Start" << endl;
                            currentLevel = 2;
                            bgFile = "sprites/Backgrounds/black.png";
                            gameState = 3;
                            totalTime = 0.0f;
                            gameClock.restart();
                        }
                        if (x == 2) { // Level 3
                            cout << "Level 3 Start" << endl;
                            currentLevel = 3;
                            bgFile = "sprites/Backgrounds/darkPurple.png";
                            gameState = 3;
                            totalTime = 0.0f;
                            gameClock.restart();
                        }
                        if (x == 3) { // Back
                            gameState = 1;
                        }

                        if (gameState == 3 && !bgFile.empty()) {
                            if (!gameTexture.loadFromFile(bgFile)) cout << "Error loading bg" << endl;
                            gameSprite.setTexture(gameTexture);
                            fitSpriteToWindow(gameSprite, window);

                            // RESET GAME VARIABLES
                            player.resetHealth();
                            score = 0;
                            scoreText.setString("Score: 0");
                            bossActive = false;
                            bossDefeated = false;
                            activeEnemies = 0;
                            activeBullets = 0;
                            activeEnemyBullets = 0;
                        }
                    }
                }
                // STATE 4: PAUSE
                else if (gameState == 4) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) pMenu.MoveUp();
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) pMenu.MoveDown();
                    if (event.key.code == sf::Keyboard::Return) {
                        int x = pMenu.GetPressedItem();
                        if (x == 0) { // Resume
                            gameState = 3;
                            gameClock.restart();
                        }
                        if (x == 1) { // Restart
                            cout << "Restarting Level.." << endl;
                            for (int i = 0; i < activeEnemies; i++) delete enemies[i];
                            activeEnemies = 0;
                            for (int i = 0; i < activeEnemyBullets; i++) delete enemyBullets[i];
                            activeEnemyBullets = 0;

                            player.resetHealth();
                            score = 0;
                            scoreText.setString("Score: 0");
                            totalTime = 0.0f;
                            bossActive = false;
                            bossDefeated = false;
                            gameClock.restart();
                            gameState = 3;
                        }
                        if (x == 2) { 
                            for (int i = 0; i < activeEnemies; i++) delete enemies[i];
                            activeEnemies = 0;
                            for (int i = 0; i < activeEnemyBullets; i++) delete enemyBullets[i];
                            activeEnemyBullets = 0;
                            gameState = 2;
                        }
                    }
                }
                // STATE 6: GAME OVER
                else if (gameState == 6) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                        gameOverScreen.MoveUp();
                    }
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                        gameOverScreen.MoveDown();
                    }
                    if (event.key.code == sf::Keyboard::Return) {
                        int x = gameOverScreen.GetPressedItem();
                        if (x == 0) { 
                            player.resetHealth();
                            score = 0;
                            scoreText.setString("Score: 0");
                            activeEnemies = 0;
                            activeBullets = 0;
                            activeEnemyBullets = 0;
                            bossActive = false;
                            gameState = 1;
                        }
                        if (x == 1) { 
                            window.close();
                        }
                    }
                }
                // HIGH SCORE
                else if (gameState == 7) {
                    if (event.key.code == sf::Keyboard::Escape) gameState = 1;
                }
                //  WIN SCREEN
                else if (gameState == 8) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        player.resetHealth();
                        score = 0;
                        scoreText.setString("Score: 0");
                        activeEnemies = 0;
                        activeBullets = 0;
                        activeEnemyBullets = 0;
                        bossActive = false;
                        bossDefeated = false;
                        gameState = 1; // Back to menu
                    }
                }
            }
        } // End PollEvent

        // gameplay logic
        if (gameState == 3) {

            float dt = gameClock.restart().asSeconds();
            totalTime += dt;

            int minutes = static_cast<int>(totalTime) / 60;
            int seconds = static_cast<int>(totalTime) % 60;
            string timeString = "Time: ";
            if (minutes < 10) {
                timeString += "0";
            }
            timeString += to_string(minutes) + ":";
            if (seconds < 10) {
                timeString += "0";
            }
            timeString += to_string(seconds);
            timeText.setString(timeString);

            // level increasing automation
            if (score >= 100 && currentLevel == 1) {
                cout << "LEVEL UP! Welcome to Level 2" << endl;
                currentLevel = 2;
                if (gameTexture.loadFromFile("sprites/Backgrounds/black.png")) {
                    gameSprite.setTexture(gameTexture);
                    fitSpriteToWindow(gameSprite, window);
                }
            }
            if (score >= 200 && currentLevel == 2) {
                cout << "LEVEL UP! Welcome to Level 3" << endl;
                currentLevel = 3;
                if (gameTexture.loadFromFile("sprites/Backgrounds/darkPurple.png")) {
                    gameSprite.setTexture(gameTexture);
                    fitSpriteToWindow(gameSprite, window);
                }
            }

            // gameOver due to health
            if (player.getHealth() <= 0) {
                gameOverScreen.setFinalScore(score);
                bool newRecord = false;
                if (score > 0) {
                    newRecord = scoreManager.updateHighScores(playerName, score);
                }
                gameOverScreen.setShowNewRecord(newRecord);

                for (int k = 0; k < activeEnemies; k++) {
                    delete enemies[k];
                }
                activeEnemies = 0;
                for (int k = 0; k < activeEnemyBullets; k++) {
                    delete enemyBullets[k];
                }
                activeEnemyBullets = 0;

                gameState = 6;
            }

            player.update(window);

            if (event.key.code == sf::Keyboard::P) {
                gameState = 4; // Pause
            }

            // 1. SPAWN ENEMIES
            float spawnInterval = 1.0f;
            if (currentLevel == 2) spawnInterval = 0.8f;
            if (currentLevel == 3) spawnInterval = 0.6f;

            // shooting logic
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {

                // rapid fire
                float currentCooldown = player.hasRapidFire() ? 0.1f : 0.2f;

                if (shootClock.getElapsedTime().asSeconds() > currentCooldown) {
                    if (activeBullets < maxBullets) {

                        shootSound.play();
                        float px = player.getSprite().getPosition().x;
                        float py = player.getSprite().getPosition().y;
                        float width = player.getSprite().getGlobalBounds().width;

                        if (player.hasDoubleFire()) {
                         
                            if (activeBullets < maxBullets - 1) {
                               
                                bullets[activeBullets] = new Bullet(px, py);
                                activeBullets++;
                                bullets[activeBullets] = new Bullet(px + width - 10, py);
                                activeBullets++;
                            }
                        }
                        else {
                            bullets[activeBullets] = new Bullet(px + width / 2 - 5, py);
                            activeBullets++;
                        }

                        shootClock.restart();
                    }
                }
            }

            if (spawnClock.getElapsedTime().asSeconds() > spawnInterval) {
                if (activeEnemies < maxEnemies) {
                    float randX = rand() % (window.getSize().x - 100) + 50;
                    float startY = -100;
                    int type = rand() % 100;

                    if (currentLevel == 1) {
                        if (type < 10) enemies[activeEnemies] = new Asteroid(randX, startY);
                        else enemies[activeEnemies] = new WeakEnemy(randX, startY);
                        activeEnemies++;
                        spawnClock.restart();
                    }
                    else if (currentLevel == 2) {
                        if (type < 20) {
                            enemies[activeEnemies] = new Asteroid(randX, startY);
                        }
                        else if (type < 60) {
                            enemies[activeEnemies] = new WeakEnemy(randX, startY);
                        }
                        else {
                            enemies[activeEnemies] = new medEnemy(randX, startY);
                        }
                        activeEnemies++;
                        spawnClock.restart();
                    }
                    else if (currentLevel == 3) {
                       
                        if (score >= 400 && !bossDefeated) {
                            if (!bossActive) {
                                for (int k = 0; k < activeEnemies; k++) delete enemies[k];
                                activeEnemies = 0;
                                enemies[0] = new BossEnemy(window.getSize().x / 2 - 100, -200);
                                activeEnemies = 1;
                                bossActive = true;
                                cout << "BOSS INCOMING!" << endl;
                            }
                        }
                        else if (!bossActive && !bossDefeated) {
                            if (type < 25) {
                                enemies[activeEnemies] = new WeakEnemy(randX, startY);
                            }
                            else if (type < 50) {
                                enemies[activeEnemies] = new medEnemy(randX, startY);
                            }
                            else if (type < 75) {
                                enemies[activeEnemies] = new Asteroid(randX, startY);
                            }
                            else {
                                enemies[activeEnemies] = new strongEnemy(randX, startY);
                            }
                            activeEnemies++;
                            spawnClock.restart();
                        }
                    }
                }
            }

            for (int i = 0; i < activeEnemies; i++) {
                if (enemies[i] != nullptr) {
                    enemies[i]->update(window);

                    // boss enmey  logic
                    if (enemies[i]->getPoints() == 5000) {
                        BossEnemy* boss = dynamic_cast<BossEnemy*>(enemies[i]);
                        if (boss && boss->shouldShoot()) {
                            if (activeEnemyBullets < maxEnemyBullets) {
                                float bx = boss->getSprite().getPosition().x + 50;
                                float by = boss->getSprite().getPosition().y + 100;
                                enemyBullets[activeEnemyBullets] = new EnemyBullet(bx, by);
                                activeEnemyBullets++;
                            }
                        }
                    }

                    // death checking 
                    if (enemies[i]->getSprite().getPosition().y > window.getSize().y || enemies[i]->getHealth() <= 0) {
                        if (enemies[i]->getHealth() <= 0) {
                            score += enemies[i]->getPoints();

                           
                            int chance = rand() % 100;
                            if (chance < 50 && activePowerUps < maxPowerUps) {
                                int pType = rand() % 3; 
                                powerUps[activePowerUps] = new PowerUp(enemies[i]->getSprite().getPosition().x,
                                    enemies[i]->getSprite().getPosition().y,
                                    pType);
                                activePowerUps++;
                            }
                          
                            if (enemies[i]->getPoints() == 5000) { 
                                bossActive = false;
                                bossDefeated = true;
                                gameState = 8; // Win
                            }
                        }
                        delete enemies[i];
                        for (int j = i; j < activeEnemies - 1; j++) enemies[j] = enemies[j + 1];
                        enemies[activeEnemies - 1] = nullptr;
                        activeEnemies--;
                        i--;
                    }
                    else if (player.getSprite().getGlobalBounds().intersects(enemies[i]->getSprite().getGlobalBounds())) {

                        if (player.hasShield()) {
                            cout << "Shield Blocked Collision!" << endl;
                        }
                        else {
                            player.takeDamage(enemies[i]->getDamage());
                        }

                        explosionSound.play();
                        delete enemies[i];
                        for (int j = i; j < activeEnemies - 1; j++) {
                            enemies[j] = enemies[j + 1];
                        }
                        enemies[activeEnemies - 1] = nullptr;
                        activeEnemies--;
                        i--;
                    }
                }
            }

            // player bullets
            for (int i = 0; i < activeBullets; i++) {
                bullets[i]->update(window);
                bool bulletRemoved = false;
                for (int j = 0; j < activeEnemies; j++) {
                    if (bullets[i]->getSprite().getGlobalBounds().intersects(enemies[j]->getSprite().getGlobalBounds())) {
                        enemies[j]->takeDamage(10);
                        delete bullets[i];
                        for (int k = i; k < activeBullets - 1; k++) bullets[k] = bullets[k + 1];
                        bullets[activeBullets - 1] = nullptr;
                        activeBullets--;
                        i--;
                        bulletRemoved = true;
                        break;
                    }
                }
                if (!bulletRemoved && bullets[i]->getSprite().getPosition().y < 0) {
                    delete bullets[i];
                    for (int k = i; k < activeBullets - 1; k++) bullets[k] = bullets[k + 1];
                    bullets[activeBullets - 1] = nullptr;
                    activeBullets--;
                    i--;
                }
            }

            // enemy bullets
            for (int i = 0; i < activeEnemyBullets; i++) {
                enemyBullets[i]->update();
                bool enemyBulletRemoved = false;
                
                // collison and bullets
                if (enemyBullets[i]->getBounds().intersects(player.getSprite().getGlobalBounds())) {

                    if (player.hasShield()) {
                        cout << "Shield Blocked Bullet!" << endl;
                    }
                    else {
                        player.takeDamage(15);
                    }

                    explosionSound.play();
                    delete enemyBullets[i];
                    for (int j = i; j < activeEnemyBullets - 1; j++) {
                        enemyBullets[j] = enemyBullets[j + 1];
                    }
                    activeEnemyBullets--;
                    i--;
                    enemyBulletRemoved = true;
                }
                if (!enemyBulletRemoved && enemyBullets[i]->getY() > window.getSize().y) {
                    delete enemyBullets[i];
                    for (int j = i; j < activeEnemyBullets - 1; j++) {
                        enemyBullets[j] = enemyBullets[j + 1];
                    }
                    activeEnemyBullets--;
                    i--;
                }
            }
            player.updatePowerUps(); 

            for (int i = 0; i < activePowerUps; i++) {
                powerUps[i]->update();

                if (player.getSprite().getGlobalBounds().intersects(powerUps[i]->getBounds())) {

                    player + *powerUps[i];

                    delete powerUps[i];
                    for (int j = i; j < activePowerUps - 1; j++) {
                        powerUps[j] = powerUps[j + 1];
                    }
                    activePowerUps--;
                    i--;
                }
                else if (powerUps[i]->getY() > window.getSize().y) {
                    delete powerUps[i];
                    for (int j = i; j < activePowerUps - 1; j++) {
                        powerUps[j] = powerUps[j + 1];
                    }
                    activePowerUps--;
                    i--;
                }
            }
            
            healthText.setString("Health: " + to_string(player.getHealth()));
            scoreText.setString("Score: " + to_string(score));
        }

        window.clear();

        if (gameState == 0) {
            window.draw(backgroundSprite);
            window.draw(startGameText);
            window.draw(pressEnter);
        }
        else if (gameState == 1) {
            mMenu.draw(window);
        }
        else if (gameState == 2) {
            sMenu.draw(window);
        }
        else if (gameState == 3) {
            if (gameTexture.getSize().x > 0) window.draw(gameSprite);
            player.draw(window);
            for (int i = 0; i < activeEnemies; i++) {
                window.draw(enemies[i]->getSprite());
                if (enemies[i]->getPoints() == 5000) {
                    BossEnemy* boss = dynamic_cast<BossEnemy*>(enemies[i]);
                    if (boss) boss->drawHealthBar(window);
                }
            }
            for (int i = 0; i < activeBullets; i++) {
                bullets[i]->draw(window);
            }
            for (int i = 0; i < activeEnemyBullets; i++) {
                enemyBullets[i]->draw(window);
            }
            for (int i = 0; i < activePowerUps; i++) {
                powerUps[i]->draw(window);
            }
            window.draw(healthText);
            window.draw(scoreText);
            window.draw(timeText);
        }
        else if (gameState == 4) {
            window.clear(sf::Color::Red);
            pMenu.draw(window);
        }
        else if (gameState == 5) {
            window.draw(backgroundSprite);
            window.draw(enterNamePrompt);
            window.draw(playerNameText);
        }
        else if (gameState == 6) {
            gameOverScreen.draw(window);
        }
        else if (gameState == 7) {
            hsScreen.draw(window);
        }
        else if (gameState == 8) {
            if (winTexture.getSize().x > 0) {
                window.draw(winSprite);
            }
            window.draw(winText);
        }

        window.display();
    }
    return 0;
}