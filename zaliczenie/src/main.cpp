#include "Spaceship.h"
#include "SpaceshipView.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>
#include <optional>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>


int main() {
    sf::RenderWindow window(sf::VideoMode({1200,800}), "Moon Landing🚀");
    window.setFramerateLimit(60);
    sf::Clock deltaClock;
    Spaceship ship;
    SpaceshipView shipView(ship);
    int iterations = 0;



    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {if (event->is<sf::Event::Closed>()) window.close(); }
        const sf::Time dt = deltaClock.restart();


        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            ship.setThrottle(1);
        } else {ship.setThrottle(0);}

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            ship.setSideThrottle(-1);
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            ship.setSideThrottle(1);
        } else { ship.setSideThrottle(0); }


        //if(dt.asSeconds() > 0.05) { dt = sf::seconds(0.05f); }

        window.clear(sf::Color(20, 20, 30));
        ship.update(dt.asSeconds());
        shipView.draw(window, ship);
        window.display();

        iterations += 1;
        if (iterations == 20) {
            std::cout << "Spaceship position: x= " << ship.getX() << " y= " << ship.getY() << "\n";
            std::cout << "Spaceship speed: vx= " << ship.getVx() << " vy= " << ship.getVy() << "\n";
            std::cout << "Spaceship fuel= " << ship.getFuel() << "\n";
            iterations = 0;
        }
    }

    return 0;
}
