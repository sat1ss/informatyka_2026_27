#pragma once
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

class Window {
    sf::RenderWindow window;
    sf::Clock deltaClock;
    Game game;
    Menu menu;
    Messages messages;
    HUD hud;
    const std::string filePath = "saveFile.txt";
    GameState currentState = GameState::Menu;

    public:
        Window(): window(sf::VideoMode({1200,800}), L"Lądowanie balona"), menu(window.getSize().x, window.getSize().y),
        messages(menu.getFont()), hud(menu.getFont()){
            window.setFramerateLimit(60);
        }

        void run(){
            while (window.isOpen()) {
                while (const std::optional event = window.pollEvent()){ handleEvents(event); }
                update();
                render();
            }
        }

        void update(){
            sf::Time dt;
            dt = deltaClock.restart();
            if(dt.asSeconds() > 0.05) { dt = sf::seconds(0.05f); }

            if (currentState == GameState::Playing) {
                game.update(dt.asSeconds());
            }
        }

        void render() {
            window.clear(sf::Color(20, 20, 30));
            if (currentState == GameState::Menu) {
                menu.draw(window);
            } else if (currentState == GameState::Playing) {
                game.render(window);
                hud.draw(window, game.getBalloon(), game.getTerrain(), game.getWind());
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

        void handleEvents(const std::optional<sf::Event> event) {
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
};
