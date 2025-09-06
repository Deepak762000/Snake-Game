#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Snake.h"
#include "Food.h"

class Game {
public:
    Game(unsigned cols = 40, unsigned rows = 30, float cell = 20.f);
    void run();

private:
    unsigned cols, rows;
    float cell;

    sf::RenderWindow window;
    sf::Font font;
    std::unique_ptr<sf::Text> scoreText;

    Snake snake;
    Food food;
    int score = 0;
    bool gameOver = false;
    bool paused = false;

    sf::Clock tick;
    float step = 0.12f;

private:
    void reset();
    void handleEvents();
    void update();
    void draw();
};
