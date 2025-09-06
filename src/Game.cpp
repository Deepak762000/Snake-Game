#include "Game.h"
#include <algorithm>
#include <stdexcept>

Game::Game(unsigned c, unsigned r, float cellSize)
    : cols(c), rows(r), cell(cellSize),
      window(sf::VideoMode({static_cast<unsigned>(cols * cell),static_cast<unsigned>(rows * cell)}, 32),"Snake Game (SFML 3)"),
      snake(cols, rows, cell),
      food(cols, rows, cell)
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("assets/font.ttf")) {
        (void)font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }

    scoreText = std::make_unique<sf::Text>(font, "Score: 0", 22);
    scoreText->setFillColor(sf::Color::White);
    scoreText->setPosition({6.f, 4.f});

    reset();
}

void Game::reset() {
    snake.reset();
    score = 0;
    gameOver = false;
    paused = false;
    food.respawn([&](const sf::Vector2i& p){ return snake.occupies(p); }); 
    tick.restart();
    step = 0.12f;
}

void Game::handleEvents() {
    while (auto ev = window.pollEvent()) {
        if (ev->is<sf::Event::Closed>()) {
            window.close();
        }
        if (auto* key = ev->getIf<sf::Event::KeyPressed>()) {
            using Key = sf::Keyboard::Key;
            switch (key->code) {
                case Key::Up:    snake.setDirection({0, -1}); break;
                case Key::Down:  snake.setDirection({0,  1}); break;
                case Key::Left:  snake.setDirection({-1, 0}); break;
                case Key::Right: snake.setDirection({1,  0}); break;
                case Key::Escape: window.close(); break;
                case Key::P: paused = !paused; break;
                case Key::R: reset(); break;
                default: break;
            }
        }
    }
}

void Game::update() {
    if (paused || gameOver) return;

    if (tick.getElapsedTime().asSeconds() >= step) {
        tick.restart();
        snake.update(gameOver);

        if (snake.head() == food.pos()) {
            snake.grow();
            score += 10;
            food.respawn([&](const sf::Vector2i& p){ return snake.occupies(p); });
            step = std::max(0.06f, step - 0.002f);
        }

        scoreText->setString("Score: " + std::to_string(score) + "   (P: Pause, R: Reset)");
    }
}

void Game::draw() {
    window.clear(sf::Color(25, 25, 25));
    snake.draw(window);
    food.draw(window);
    window.draw(*scoreText);
    window.display();
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        draw();
    }
}
