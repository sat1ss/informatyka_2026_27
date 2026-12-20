#include "Game.h"
#include "Menu.h"
#include "Messages.h"
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>


enum class GameState { Menu, Playing, Instruction, Results, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({1200,800}), "Moon Landing");
    window.setFramerateLimit(60);
    sf::Clock deltaClock;
    const std::string filePath = "saveFile.txt";
    int iterations = 0;

    Game game;
    Menu menu(window.getSize().x, window.getSize().y);
    GameState currentState = GameState::Menu;
    Messages comunicats(menu.getFont());

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) { currentState = GameState::Exiting; }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) { menu.moveUp(); }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) { menu.moveDown(); }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) { currentState = GameState::Exiting; }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        switch (menu.getSelectedItem()) {
                            case 0:
                                game = Game();
                                currentState = GameState::Playing;
                                break;
                            case 1: if(game.loadFromFile(filePath)){
                                    currentState = GameState::Playing;
                                } else {
                                    std::cout << "Brak poprawnego pliku do załadowania zapisu!\n\n\n";
                                    currentState = GameState::Menu;
                                }
                                break;
                            case 2: currentState = GameState::Instruction; break;
                            case 3: currentState = GameState::Exiting; break;
                        }
                    }
                } else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape && currentState != GameState::Exiting) {
                    currentState = GameState::Menu;
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Z && currentState == GameState::Playing && !game.isGameOver()) {
                    game.saveToFile(filePath);
                }
            }

        }


        sf::Time dt = deltaClock.restart();
        if(dt.asSeconds() > 0.05) { dt = sf::seconds(0.05f); }


        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu) {
            menu.draw(window);
        } else if (currentState == GameState::Playing) {
            game.update(dt.asSeconds(), iterations);
            game.render(window);
            if (game.isGameWon()) {
                window.draw(comunicats.getWin());
            } else if (game.isGameOver()) {
                window.draw(comunicats.getLose());
            }
        } else if (currentState == GameState::Exiting) {
            window.close();
        } else if (currentState == GameState::Instruction){
            window.draw(comunicats.getTutorial());
        }
        window.display();

        if (iterations == 20) { iterations = 0; }
        iterations += 1;
    }

    return 0;
}
