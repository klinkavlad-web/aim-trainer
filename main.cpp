outer.setFillColor(sf::Color(c.r, c.g, c.b, 70));
        inner.setRadius(r * 0.85f); inner.setOrigin(r * 0.85f, r * 0.85f);
        inner.setPosition(pos);
        inner.setFillColor(sf::Color(c.r, c.g, c.b, 180));
        inner.setOutlineThickness(3.f);
        inner.setOutlineColor(sf::Color(255, 255, 255, 220));
        core.setRadius(r * 0.5f); core.setOrigin(r * 0.5f, r * 0.5f);
        core.setPosition(pos);
        core.setFillColor(sf::Color(255, 255, 255, 200));
    }
    bool contains(sf::Vector2f p) const {
        sf::Vector2f d = p - position;
        float rr = radius * scale;
        return d.x*d.x + d.y*d.y <= rr*rr;
    }
    void update(float dt, sf::Vector2f ws, int mode) {
        if (scale < 1.f) scale = std::min(1.f, scale + dt * 7.f);
        pulse += dt * 4.f;
        float s = scale * (1.f + 0.05f * std::sin(pulse));
        if (mode == 1) {
            phase += dt * 1.8f;
            sf::Vector2f goal = {
                ws.x*0.5f + std::sin(phase) * ws.x * 0.32f,
                ws.y*0.5f + std::cos(phase * 1.3f) * ws.y * 0.28f
            };
            sf::Vector2f d = goal - position;
            float l = std::sqrt(d.x*d.x + d.y*d.y);
            if (l > 1.f) { d /= l; position += d * 320.f * dt; }
        } else if (mode == 3) {
            phase += dt * 0.9f;
            float a = phase + index * (6.28318f / 6.f);
            position = {
                ws.x*0.5f + std::cos(a) * 260.f,
                ws.y*0.5f + std::sin(a) * 260.f * 0.75f
            };
        }
        outer.setScale(s,s); inner.setScale(s,s); core.setScale(s,s);
        outer.setPosition(position); inner.setPosition(position); core.setPosition(position);
    }
    void draw(sf::RenderWindow& w, bool glow) const {
        if (glow) {
            sf::CircleShape g = outer;
            g.setScale(outer.getScale().x * 1.6f, outer.getScale().y * 1.6f);
            g.setFillColor(sf::Color(color.r, color.g, color.b, 40));
            w.draw(g);
        }
        w.draw(outer); w.draw(inner); w.draw(core);
    }
};

struct Button {
    sf::RectangleShape box;
    sf::Text label;
    bool hovered = false, hasFont;
    Button(const std::string& s, sf::Font& f, sf::Vector2f pos, sf::Vector2f sz, bool ok)
        : hasFont(ok) {
        box.setPosition(pos); box.setSize(sz);
        box.setFillColor(sf::Color(30,30,55,220));
        box.setOutlineThickness(2.f);
        box.setOutlineColor(sf::Color(120,160,255));
        label.setFont(f); label.setString(s);
        label.setCharacterSize(20); label.setFillColor(sf::Color::White);
        sf::FloatRect tb = label.getLocalBounds();
        label.setOrigin(tb.left + tb.width/2, tb.top + tb.height/2);
        label.setPosition(pos.x + sz.x/2, pos.y + sz.y/2);
    }
    void hover(sf::Vector2f m) {
        hovered = box.getGlobalBounds().contains(m);
        box.setFillColor(hovered ? sf::Color(70,90,160,240) : sf::Color(30,30,55,220));
    }
    bool clicked() const { return hovered && sf::Mouse::isButtonPressed(sf::Mouse::Left); }
    void draw(sf::RenderWindow& w) const { w.draw(box); if (hasFont) w.draw(label); }
};

struct Star {
    sf::CircleShape shape;
    float speed;
    Star() {
        shape.setRadius(randF(0.5f, 2.f));
        shape.setPosition(randF(0, 1024), randF(0, 768));
        shape.setFillColor(sf::Color(200,200,255,(sf::Uint8)randI(40,160)));
        speed = randF(5.f, 30.f);
    }
    void update(float dt) {
        shape.move(0, speed * dt);
        if (shape.getPosition().y > 768)
            shape.setPosition(randF(0, 1024), -5);
    }
};
else if (screen == Screen::Settings) screen = Screen::Menu;
                }
                if (screen == Screen::Game && e.key.code == sf::Keyboard::R) resetGame();
            }
            if (e.type == sf::Event::MouseButtonPressed &&
                e.mouseButton.button == sf::Mouse::Left) {
                if (screen == Screen::Menu) {
                    if (btnPlay.clicked()) resetGame();
                    if (btnSet.clicked()) screen = Screen::Settings;
                    if (btnExit.clicked()) window.close();
                } else if (screen == Screen::Settings) {
                    if (btnBack.clicked()) { cfg.save("settings.cfg"); screen = Screen::Menu; }
                    if (btnM0.clicked()) cfg.gameMode = 0;
                    if (btnM1.clicked()) cfg.gameMode = 1;
                    if (btnM2.clicked()) cfg.gameMode = 2;
                    if (btnM3.clicked()) cfg.gameMode = 3;
                } else if (screen == Screen::Game) {
                    if (cfg.soundEnabled) vShoot.play();
                    bool hit = false;
                    for (auto& t : targets) {
                        if (t.contains(mouse)) {
                            hit = true;
                            combo++;
                            score += 1 + combo / 5;
                            for (int i = 0; i < 12; ++i)
                                particles.emplace_back(mouse, t.color, 4.f);
                            if (cfg.soundEnabled) vHit.play();
                            if (cfg.screenShake) shakeAmount = 6.f;
                            if (cfg.gameMode == 0) spawnAim();
                            else if (cfg.gameMode == 2 || cfg.gameMode == 3) {
                                t.position = {randF(80, 944), randF(80, 688)};
                                t.scale = 0.f;
                            }
                            break;
                        }
                    }
                    if (!hit) {
                        missed++; combo = 0;
                        if (cfg.soundEnabled) vMiss.play();
                        if (cfg.screenShake) shakeAmount = 10.f;
                    }
                } else if (screen == Screen::GameOver) {
                    if (btnAgain.clicked()) resetGame();
                    if (btnToMenu.clicked()) screen = Screen::Menu;
                }
            }
        } 
window.draw(t);
                t.setFillColor(sf::Color(255, 220, 120));
                t.setPosition(25, 78);
                t.setString("Время: " + std::to_string((int)timeLeft));
                window.draw(t);
                if (screen == Screen::Paused) {
                    sf::RectangleShape ov({(float)window.getSize().x, (float)window.getSize().y});
                    ov.setFillColor(sf::Color(0,0,0,180));
                    window.draw(ov);
                    sf::Text p; p.setFont(font);
                    p.setString("ПАУЗА\nEsc — продолжить");
                    p.setCharacterSize(44); p.setFillColor(sf::Color::White);
                    sf::FloatRect b = p.getLocalBounds();
                    p.setOrigin(b.left + b.width/2, b.top + b.height/2);
                    p.setPosition(512, 384);
                    window.draw(p);
                }
            }
        } else if (screen == Screen::GameOver) {
            if (fontOk) {
                sf::Text t; t.setFont(font);
                t.setString("ИГРА ОКОНЧЕНА\n\nОчки: " + std::to_string(score) +
                            "\nПромахи: " + std::to_string(missed));
                t.setCharacterSize(48); t.setFillColor(sf::Color(255, 200, 80));
                sf::FloatRect b = t.getLocalBounds();
                t.setOrigin(b.left + b.width/2, b.top + b.height/2);
                t.setPosition(512, 320);
                window.draw(t);
            }
            btnAgain.draw(window); btnToMenu.draw(window);
        }

        cursor.setPosition(mouse);
        window.draw(cursor);
        window.display();
    }
    cfg.save("settings.cfg");
    return 0;
}
