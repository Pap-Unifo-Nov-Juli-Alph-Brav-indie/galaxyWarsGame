#include "player.h"

using namespace std;

// Constructor
Player::Player(float startX, float startY) {
   
    if (!texture.loadFromFile("sprites/PNG/playerShip2_orange.png")) {
        cout << "Error: Player texture not found!" << endl;
    }
    sprite.setTexture(texture);
    sprite.setPosition(startX, startY);
    sprite.setScale(1.0f, 1.0f);

    speed = 7.0f;
    health = 100;
    maxHealth = 100;
    active = true;

  
    isShieldActive = false;
    isDoubleFireActive = false;
    isRapidFireActive = false;
    powerUpDuration = 5.0f;

    
    if (!shieldTexture.loadFromFile("sprites/PNG/Effects/shield3.png")) {
        cout << "Note: Shield texture missing (using default behavior)" << endl;
    }
    shieldSprite.setTexture(shieldTexture);

   
    if (shieldTexture.getSize().x > 0) {
        sf::Vector2u sSize = shieldTexture.getSize();
        shieldSprite.setOrigin(sSize.x / 2.0f, sSize.y / 2.0f);
    }
    shieldSprite.setScale(1.2f, 1.2f); 
    shieldSprite.setColor(sf::Color(255, 255, 255, 150));

    
    fireEffect.setRadius(5.f);
    fireEffect.setFillColor(sf::Color::Red);
    fireEffect.setOrigin(5.f, 5.f);
}


void Player::operator+(const PowerUp& p) {
    int type = p.getType();

    //
    if (type == sheild) {
        isShieldActive = true;
        cout << "Shield Activated!" << endl;
    }
    else if (type == doubleFire) {
        isDoubleFireActive = true;
        cout << " Double Fire Activated!" << endl;
    }
    else if (type == rapidFire) {
        isRapidFireActive = true;
        cout << " Rapid Fire Activated!" << endl;
    }

    // Reset timer
    powerUpTimer.restart();
}

void Player::updatePowerUps() {
    if ((isShieldActive || isDoubleFireActive || isRapidFireActive) &&
        powerUpTimer.getElapsedTime().asSeconds() > powerUpDuration) {

        cout << "PowerUp Expired." << endl;
        isShieldActive = false;
        isDoubleFireActive = false;
        isRapidFireActive = false;
    }
}


bool Player::hasShield() { return isShieldActive; }
bool Player::hasDoubleFire() { return isDoubleFireActive; }
bool Player::hasRapidFire() { return isRapidFireActive; }

void Player::update(sf::RenderWindow& window) {

    updatePowerUps();

    
    float currentSpeed = speed * 1.0;
    sf::Vector2f movement(0.0f, 0.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        movement.x -= currentSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        movement.x += currentSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        movement.y -= currentSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        movement.y += currentSpeed;

    sprite.move(movement);

    
    float shipWidth = sprite.getGlobalBounds().width;
    float shipHeight = sprite.getGlobalBounds().height;
    sf::Vector2u windowSize = window.getSize();

    if (sprite.getPosition().x < 0)
        sprite.setPosition(0, sprite.getPosition().y);
    if (sprite.getPosition().x > windowSize.x - shipWidth)
        sprite.setPosition(windowSize.x - shipWidth, sprite.getPosition().y);
    if (sprite.getPosition().y < 0)
        sprite.setPosition(sprite.getPosition().x, 0);
    if (sprite.getPosition().y > windowSize.y - shipHeight)
        sprite.setPosition(sprite.getPosition().x, windowSize.y - shipHeight);

   
    if (isShieldActive) {
  
        float centerX = sprite.getPosition().x + shipWidth / 2.0f;
        float centerY = sprite.getPosition().y + shipHeight / 2.0f;
        shieldSprite.setPosition(centerX, centerY);
        shieldSprite.rotate(1.0f); 
    }

    if (isDoubleFireActive || isRapidFireActive) {
        float centerX = sprite.getPosition().x + shipWidth / 2.0f;
        float centerY = sprite.getPosition().y + shipHeight / 2.0f;
        fireEffect.setPosition(centerX, centerY);
    }
}


void Player::draw(sf::RenderWindow& window) {
    if (active) {
        
        window.draw(sprite);

        
        if (isShieldActive) {
            window.draw(shieldSprite);
        }

        
        if (isDoubleFireActive || isRapidFireActive) {
            window.draw(fireEffect);
        }
    }
}