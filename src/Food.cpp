#include "Food.h"
#include <random>

Food::Food(unsigned c, unsigned r, float s)
    : cols(c), rows(r), cell(s) {
    position = {0, 0};
}

void Food::respawn(const std::function<bool(const sf::Vector2i&)>& isBlocked) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dx(0, static_cast<int>(cols) - 1);
    std::uniform_int_distribution<int> dy(0, static_cast<int>(rows) - 1);

    sf::Vector2i p;
    do { p = {dx(rng), dy(rng)}; } while (isBlocked(p));
    position = p;
}

void Food::draw(sf::RenderWindow& win) const {
    sf::RectangleShape rect({cell, cell});
    rect.setFillColor(sf::Color(220, 80, 80));
    rect.setPosition({position.x * cell, position.y * cell});
    win.draw(rect);
}
