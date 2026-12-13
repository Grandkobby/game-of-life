#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>

class Button {
public:
    Button(std::string textureLocation) {
        if (!buttonTexture.loadFromFile(textureLocation)) {
            throw std::runtime_error("Image file not found");
        }

        buttonSprite.setTexture(buttonTexture, true);
    }

    void setScale(sf::Vector2f scale) {
        buttonSprite.setScale(scale);
        
    }

    void setPosition(sf::Vector2f pos) {
        buttonSprite.setPosition(pos);
    }

    void draw(sf::RenderWindow &window) {
        window.draw(buttonSprite);
    }

    bool isclicked(sf::Vector2i &pos) {
        sf::Vector2f buttonSize = buttonSprite.getGlobalBounds().size;
        sf::Vector2f buttonPosition = buttonSprite.getPosition();
        bool inX = pos.x >= buttonPosition.x && pos.x <= buttonPosition.x + buttonSize.x;
        bool inY = pos.y >= buttonPosition.y && pos.y <= buttonPosition.y + buttonSize.y;

        return inX && inY;
    }

private:
    sf::Texture buttonTexture;
    sf::Sprite buttonSprite = sf::Sprite(buttonTexture);
};

#endif