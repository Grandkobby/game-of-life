#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <SFML/Graphics.hpp>

class World {
public:
    using worldMatrix = std::vector<std::vector<bool>>;
    World(sf::Vector2i size) : cells(size.x, std::vector<bool>(size.y, false)) {
        worldSize = size;
        cellBuffer = cells;
    }
    void draw(sf::RenderWindow &window);
    void reset();
    void updateOnClick(const sf::Vector2i &pos);
    void simulate();

private:
    worldMatrix cells;
    worldMatrix cellBuffer;
    sf::Vector2f cellSize;
    sf::Vector2f origin;
    sf::Vector2i worldSize;
    float leftMargin = 200.f;
};

#endif