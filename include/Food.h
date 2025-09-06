#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

class Food {
public:
    Food(unsigned cols = 40, unsigned rows = 30, float cell = 20.f);
    
    void respawn(const std::function<bool(const sf::Vector2i&)>& isBlocked);
    sf::Vector2i pos() const { return position; }
    void draw(sf::RenderWindow& win) const;

private:
    unsigned cols, rows;
    float cell;
    sf::Vector2i position;
};
