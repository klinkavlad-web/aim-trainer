#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <random>
#include <ctime>

std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
float randF(float a, float b) { return a + (b - a) * (rng() / (float)rng.max()); }

int main() {
    sf::RenderWindow window(sf::VideoMode(1024, 768), "Aim Trainer");
    window.setFramerateLimit(144);
    window.setMouseCursorVisible(false);

    sf::Font font;
    bool fontOk = font.loadFromFile("arial.ttf");
    if (!fontOk) font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    int score = 0, missed = 0;
    float timeLeft = 30.f;
    float radius = 25.f;
    bool gameOver = false;

    sf::CircleShape target(radius);
    target.setOrigin(radius, radius);
    target.setFillColor(sf::Color::Red);
    target.setOutlineThickness(3.f);
    target.setOutlineColor(sf::Color::White);
    target.setPosition(randF(80, 944), randF(80, 688));

    sf::CircleShape cursor(12.f);
    cursor.setOrigin(12.f, 12.f);
    cursor.setFillColor(sf::Color::Transparent);
    cursor.setOutlineThickness(2.f);
    cursor.setOutlineColor(sf::Color::Cyan);

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Vector2i mp = sf::Mouse::getPosition(window);
        sf::Vector2f mouse = window.mapPixelToCoords(mp);

        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (e.type == sf::Event::MouseButtonPressed &&
                e.mouseButton.button == sf::Mouse::Left && !gameOver) {
                sf::Vector2f d = mouse - target.getPosition();
                if (d.x * d.x + d.y * d.y <= radius * radius) {
                    score++;
                    target.setPosition(randF(80, 944), randF(80, 688));
                } else {
                    missed++;
                }
            }
            if (e.type == sf::Event::KeyPressed &&
                e.key.code == sf::Keyboard::R) {
                score = missed = 0;
                timeLeft = 30.f;
                gameOver = false;
                target.setPosition(randF(80, 944), randF(80, 688));
            }
        }

        if (!gameOver) {
            timeLeft -= dt;
            if (timeLeft <= 0.f) { timeLeft = 0.f; gameOver = true; }
        }

        window.clear(sf::Color(15, 15, 30));

        for (int i = 0; i < 40; ++i) {
            sf::RectangleShape s({(float)window.getSize().x, 20});
            s.setPosition(0, i * 20);
            int c = 15 + i / 2;
            s.setFillColor(sf::Color(c, c, c + 10));
            window.draw(s);
        }

        if (!gameOver) {
            window.draw(target);

            if (fontOk) {
                sf::Text t;
                t.setFont(font);
                t.setCharacterSize(24);
                t.setFillColor(sf::Color::White);
                t.setPosition(20, 20);
                t.setString("Score: " + std::to_string(score));
                window.draw(t);

                t.setFillColor(sf::Color::Cyan);
                t.setPosition(20, 50);
                t.setString("Missed: " + std::to_string(missed));
                window.draw(t);

                t.setFillColor(sf::Color::Yellow);
                t.setPosition(20, 80);
                t.setString("Time: " + std::to_string((int)timeLeft));
                window.draw(t);
            }
        } else if (fontOk) {
            sf::Text t;
            t.setFont(font);
            t.setString("GAME OVER\n\nScore: " + std::to_string(score) +
                        "\nPress R to restart");
            t.setCharacterSize(48);
            t.setFillColor(sf::Color::White);
            sf::FloatRect b = t.getLocalBounds();
            t.setOrigin(b.left + b.width / 2, b.top + b.height / 2);
            t.setPosition(512, 384);
            window.draw(t);
        }

        cursor.setPosition(mouse);
        window.draw(cursor);
        window.display();
    }
    return 0;
}
