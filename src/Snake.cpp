#include "Snake.h"
#include <algorithm>

Snake::Snake(unsigned c, unsigned r, float s)
    : cols(c), rows(r), cell(s) {
    reset();
}

void Snake::reset() {
    body.clear();
    sf::Vector2i start(static_cast<int>(cols / 2), static_cast<int>(rows / 2));
    body.push_front(start);
    body.push_back({start.x - 1, start.y});
    body.push_back({start.x - 2, start.y});
    dir = {1, 0};
}

void Snake::setDirection(sf::Vector2i ndir) {
    if (body.size() >= 2 && body[0] + ndir == body[1]) return;
    dir = ndir;
}

sf::Vector2i Snake::head() const {
    return body.front();
}

bool Snake::occupies(const sf::Vector2i& p) const {
    return std::any_of(body.begin(), body.end(), [&](const auto& b){ return b == p; });
}

void Snake::update(bool& gameOver) {
    sf::Vector2i next = body.front() + dir;

    if (next.x < 0 || next.y < 0 || next.x >= static_cast<int>(cols) || next.y >= static_cast<int>(rows)) {
        gameOver = true;
        return;
    }
    if (std::any_of(body.begin(), body.end(), [&](const auto& b){ return b == next; })) {
        gameOver = true;
        return;
    }

    body.push_front(next);
    body.pop_back();
}

void Snake::grow() {
    body.push_back(body.back());
}

void Snake::draw(sf::RenderWindow& win) const {
    sf::RectangleShape rect({cell, cell});
    for (std::size_t i = 0; i < body.size(); ++i) {
        rect.setPosition({body[i].x * cell, body[i].y * cell});
        rect.setFillColor(i == 0 ? sf::Color(90, 220, 140) : sf::Color(70, 170, 120));
        win.draw(rect);
    }
}
