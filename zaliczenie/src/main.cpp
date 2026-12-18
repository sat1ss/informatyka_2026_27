#include "Game.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>


enum class GameState { Menu, Playing, Score, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({1200,800}), "Moon Landing");
    window.setFramerateLimit(60);
    sf::Clock deltaClock;
    Game game;
    int iterations = 0;


    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {if (event->is<sf::Event::Closed>()) window.close(); }
        sf::Time dt = deltaClock.restart();
        if(dt.asSeconds() > 0.05) { dt = sf::seconds(0.05f); }


        window.clear(sf::Color(20, 20, 30));
        game.update(dt.asSeconds(), iterations);
        game.render(window);
        window.display();

        if (iterations == 20) { iterations = 0; }
        iterations += 1;
    }

    return 0;
}
