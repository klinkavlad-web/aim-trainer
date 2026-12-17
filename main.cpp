for (int i = 0; i < 40; ++i) {
            sf::RectangleShape strip({(float)window.getSize().x, 20});
            strip.setPosition(0, i * 20);
            int c = 8 + i / 2;
            strip.setFillColor(sf::Color(c, c, c + 12));
            window.draw(strip);
        }
        for (auto& s : stars) window.draw(s.shape);

        if (screen == Screen::Menu) {
            btnPlay.draw(window);
            btnSet.draw(window);
            btnRec.draw(window);
            btnExit.draw(window);

            if (fontOk) {
                sf::Text title;
                title.setFont(font);
                title.setString("AIM TRAINER");
                title.setCharacterSize(72);
                title.setFillColor(sf::Color(120, 200, 255));
                title.setOutlineThickness(2.f);
                title.setOutlineColor(sf::Color(60, 100, 180));
                sf::FloatRect tb = title.getLocalBounds();
                title.setOrigin(tb.left + tb.width/2, tb.top + tb.height/2);
                title.setPosition(512, 120);
                window.draw(title);
            }
        }
        else if (screen == Screen::Settings) {
            slRadius.draw(window);
            slSens.draw(window);
            slTime.draw(window);
            btnBack.draw(window);
            btnM0.draw(window); btnM1.draw(window);
            btnM2.draw(window); btnM3.draw(window);
            btnSound.draw(window); btnColor.draw(window);
            btnShake.draw(window); btnGlow.draw(window);

            if (fontOk) {
                sf::Text t;
                t.setFont(font);
                t.setCharacterSize(20);
                t.setFillColor(sf::Color::White);

                t.setString("Радиус мишени: " + std::to_string((int)slRadius.value));
                t.setPosition(340, 240);
                window.draw(t);

                t.setString("Чувствительность: " +
                            std::to_string((int)(slSens.value * 100)) + "%");
                t.setPosition(340, 300);
                window.draw(t);

                t.setString("Время: " + std::to_string((int)slTime.value) + "с");
                t.setPosition(340, 350);
                window.draw(t);

                t.setString("РЕЖИМ");
                t.setPosition(320, 95);
                t.setFillColor(sf::Color(255, 220, 120));
                window.draw(t);

                sf::RectangleShape swatch({40, 40});
                swatch.setPosition(560, 455);
                swatch.setFillColor(cfg.targetColor());
                swatch.setOutlineThickness(2.f);
                swatch.setOutlineColor(sf::Color::White);
                window.draw(swatch);
            }
        }
        else if (screen == Screen::Game || screen == Screen::Paused) {
            for (auto& t : targets) t.draw(window, cfg.glowEnabled);
            for (auto& p : particles) window.draw(p.shape);

            sf::RectangleShape hud({300, 140});
            hud.setPosition(15, 15);
            hud.setFillColor(sf::Color(0, 0, 0, 140));
            hud.setOutlineThickness(2.f);
            hud.setOutlineColor(sf::Color(
