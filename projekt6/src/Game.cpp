#include <SFML/Graphics/RenderTarget.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Stone.h"
#include <algorithm>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Game::Game()
: m_paletka(400.f, 560.f, 100.f, 20.f, 8.f), // x,y,szer,wys, predkosc
  m_pilka(400.f, 300.f, 4.f, 3.f, 8.f) { // x,y,vx,vy,radius
    const float WIDTH = 800.f;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}


void Game::update(sf::Time /*dt*/) {
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { m_paletka.moveLeft(); }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { m_paletka.moveRight(); }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH);
    if (m_pilka.collidePaddle(m_paletka)) { std::cout << "HIT PADDLE\n"; }

    sf::FloatRect pilkaBounds({m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()}, {2.f * m_pilka.getRadius(), 2.f * m_pilka.getRadius()});
    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed() && blok.getGlobalBounds().findIntersection(pilkaBounds)) {
            blok.trafienie();
            m_pilka.bounceY();
            break;
        }
    }

    m_bloki.erase(std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& b) { return b.isDestroyed(); }), m_bloki.end());

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_koniecGry = true;
    }

    std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY() << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (auto& blok : m_bloki) { blok.draw(target); }
}
