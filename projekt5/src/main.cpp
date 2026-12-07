#include <iostream>
#include <optional>
#include "main.h"
#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({640u, 480u}), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f); // x,y,szer,wys, predkosc
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f); // x,y,vx,vy,radius

    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }


    while(window.isOpen()) {
        while (const std::optional event = window.pollEvent()) { if (event->is<sf::Event::Closed>()) window.close(); }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { pal.moveLeft(); }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { pal.moveRight(); }
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(pal)) { std::cout << "HIT PADDLE\n"; }

        sf::FloatRect pilkaBounds({pilka.getX() - pilka.getRadius(), pilka.getY() - pilka.getRadius()}, {2.f * pilka.getRadius(), 2.f * pilka.getRadius()});
        for (auto& blok : bloki) {
            if (!blok.isDestroyed() && blok.getGlobalBounds().findIntersection(pilkaBounds)) {
                blok.trafienie();
                pilka.bounceY();
                break;
            }
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        for (auto& blok : bloki) { blok.draw(window); }
        window.display();

        std::cout << "x=" << pilka.getX() << " y=" << pilka.getY() << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;

    }

    return 0;
}
