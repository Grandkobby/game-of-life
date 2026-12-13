#include "World.h"
#include <iostream>

void World::draw(sf::RenderWindow &window) {
    float window_w = static_cast<float>(window.getSize().x);
    float window_h = static_cast<float>(window.getSize().y);

    float spaceX = (window_w - leftMargin) / cells[0].size();
    float spaceY = window_h / cells.size();

    sf::RectangleShape cell;

    for (int i = 0; i < cells.size(); i++) {
        for (int j = 0; j < cells[0].size(); j++) {
            cellSize.x = spaceX - 1.f;
            cellSize.y = spaceY - 1.f;

            origin = {cellSize.x/2, cellSize.y/2};
            cell.setOrigin(origin);

            cell.setSize(cellSize);
            cell.setPosition({(leftMargin + j*spaceX) + origin.x, (i*spaceY) + origin.y});

            if (cells[i][j]) {
                cell.setFillColor(sf::Color::Black);
            } else {
                cell.setFillColor(sf::Color::White);
            }
            window.draw(cell);
        }
    }
}

void World::updateOnClick(const sf::Vector2i &pos) {
    if (pos.x < leftMargin || pos.y < 0) return;

    int x = static_cast<int>((pos.x - leftMargin) / (cellSize.x + 1.f));
    int y = static_cast<int>(pos.y / (cellSize.y + 1.f));

    if (x < worldSize.x && y < worldSize.y) {
        cells[y][x] = !cells[y][x];
        cellBuffer = cells;
    }
}

void World::reset() {
    for (int y = 0; y < worldSize.y; ++y) {
        for (int x = 0; x < worldSize.x; ++x) {
            cells[y][x] = false;
            cellBuffer[y][x] = false;
        }
    }
}

void World::simulate() {
    int liveCellCount = 0;
    int directions[8][2] = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1},
        {-1, 1}, {1, 1}, {-1, -1}, {1, -1}
    };

    for (int y = 0; y < worldSize.y; ++y) {
        for (int x = 0; x < worldSize.x; ++x) {
            for (auto &dir : directions) {
                int newX = x + dir[0];
                int newY = y + dir[1];

                if (newX < 0 || newX >= worldSize.x) continue;
                if (newY < 0 || newY >= worldSize.y) continue;

                if (cellBuffer[newY][newX]) {
                    liveCellCount += 1;
                }
            }

            if (!cells[y][x] && liveCellCount == 3) {
                cells[y][x] = true;
            } else if (cells[y][x] && (liveCellCount < 2 || liveCellCount > 3)) {
                cells[y][x] = false;
            }

            liveCellCount = 0;
        }
    }

    cellBuffer = cells;
}
