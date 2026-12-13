#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

#include "World.h"
#include "Button.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Game of Life", sf::State::Windowed);
    window.setFramerateLimit(60);
    window.setMinimumSize(sf::Vector2u(700, 500));

    sf::Vector2i mousePosition;
    World gameWorld({40, 40});

    Button startButton("assets\\start_button.png");
    startButton.setScale({3.f, 3.f});
    startButton.setPosition({3.f, 20.f});

    Button stopButton("assets\\stop_button.png");
    stopButton.setScale({3.f, 3.f});
    stopButton.setPosition({3.f, 80.f});
    
    Button resetButton("assets\\reset_button.png");
    resetButton.setScale({3.f, 3.f});
    resetButton.setPosition({3.f, 140.f});

    sf::RectangleShape box({150.f, 50.f});
    box.setFillColor(sf::Color(58, 58, 58));
    box.setPosition({3.f, 235.f});

    unsigned int generation = 0;

    sf::Font font("font\\JetBrainsMonoNerdFont-Medium.ttf");
    sf::Text title(font, "Time Line", 25);
    title.setPosition({5.f, 208.f});

    sf::Text timeLine(font, "0", 40);
    timeLine.setPosition({5.f, 235.f});

    bool simulate = false;
    sf::Clock clock;

    while (window.isOpen()) {
        while (std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (event->is<sf::Event::Resized>()) {
                sf::View view(sf::FloatRect({0.f, 0.f}, sf::Vector2f(window.getSize())));
                window.setView(view);
            } else if (auto *mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    gameWorld.updateOnClick(mousePosition);

                    if (startButton.isclicked(mousePosition)) {
                        simulate = true;
                    }

                    if (stopButton.isclicked(mousePosition)) {
                        simulate = false;
                    }

                    if (resetButton.isclicked(mousePosition)) {
                        gameWorld.reset();
                        simulate = false;
                        generation = 0;
                    }
                }
            }
        }

        mousePosition = sf::Mouse::getPosition(window);
        timeLine.setString(std::to_string(generation));

        window.clear(sf::Color(64, 64, 64));

        gameWorld.draw(window);
        if (simulate && clock.getElapsedTime().asSeconds() >= 0.4f) {
            gameWorld.simulate();
            generation += 1;
            clock.restart();
        }

        startButton.draw(window);
        stopButton.draw(window);
        resetButton.draw(window);
        window.draw(title);
        window.draw(box);
        window.draw(timeLine);

        window.display();
    }

    return 0;
}