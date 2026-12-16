#include "Spaceship.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <iostream>
#include <optional>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>


int main() {
    sf::RenderWindow window(sf::VideoMode({1200,800}), "Spaceship landing🚀");
    window.setFramerateLimit(60);
    sf::Clock deltaClock;

    Spaceship ship;
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {if (event->is<sf::Event::Closed>()) window.close(); }
        const sf::Time dt = deltaClock.restart();

        window.clear(sf::Color(20, 20, 30));
        ship.update(dt.asSeconds());
        ship.draw(window);
        window.display();

        std::cout << "Spaceship position: x= " << ship.getX() << " y= " << ship.getY() << "\n";
        std::cout << "Spaceship speed: vx= " << ship.getVx() << " vy= " << ship.getVy() << "\n";
    }

    return 0;
}
