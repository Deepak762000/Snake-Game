#pragma once
#include <SFML/Graphics.hpp>
#include <deque>

class Snake {
public:
    Snake(unsigned cols = 40, unsigned rows = 30, float cell = 20.f);

    void reset();
    void update(bool& gameOver);
    void grow();
    void setDirection(sf::Vector2i dir);
    sf::Vector2i head() const;
    bool occupies(const sf::Vector2i& p) const;
    void draw(sf::RenderWindow& win) const;

private:
    unsigned cols, rows;
    float cell;

    std::deque<sf::Vector2i> body;
    sf::Vector2i dir;
};
