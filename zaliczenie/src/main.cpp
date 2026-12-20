#include "Game.h"
#include "Menu.h"
#include "Messages.h"
#include "HUD.h"
#include <optional>
#include <iostream>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>


enum class GameState { Menu, Playing, Instruction, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({1200,800}), "Moon Landing");
    window.setFramerateLimit(60);
    sf::Clock deltaClock;
    const std::string filePath = "saveFile.txt";

    Game game;
    Menu menu(window.getSize().x, window.getSize().y);
    Messages messages(menu.getFont());
    HUD hud(menu.getFont());
    GameState currentState = GameState::Menu;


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
            game.update(dt.asSeconds());
            game.render(window);
            hud.draw(window, game.getShip());
            if (game.isGameWon()) {
                window.draw(messages.getWin());
            } else if (game.isGameOver()) {
                window.draw(messages.getLose());
            }
        } else if (currentState == GameState::Exiting) {
            window.close();
        } else if (currentState == GameState::Instruction){
            window.draw(messages.getTutorial());
        }
        window.display();
    }

    return 0;
}
