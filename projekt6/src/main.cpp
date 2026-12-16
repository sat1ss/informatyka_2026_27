#include <SFML/Graphics.hpp>
#include <optional>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    // Zapisywanie wyników nie jest częścią tego zadania
    sf::Text wyniki(menu.getFont(), L"Brak zapisanych wyników\n\nESC - powrót do menu", 28);
    wyniki.setPosition({200.f, 230.f});

    while (window.isOpen())
    {
        // --- Obsługa zdarzeń ---
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                currentState = GameState::Exiting;
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == GameState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) { menu.moveUp(); }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) { menu.moveDown(); }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) { currentState = GameState::Exiting; }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        switch (menu.getSelectedItem())
                        {
                            case 0:
                                game = Game(); // każda nowa gra zaczyna się od początku
                                currentState = GameState::Playing;
                                break;
                            case 1: currentState = GameState::Scores; break;
                            case 2: currentState = GameState::Exiting; break;
                        }
                    }
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape
                         && currentState != GameState::Exiting)
                {
                    currentState = GameState::Menu; // wyjście z gry lub z wyników
                }
            }
        }

        if (currentState == GameState::Exiting)
        {
            window.close();
            break;
        }

        // --- Aktualizacja ---
        const sf::Time dt = deltaClock.restart();
        if (currentState == GameState::Playing)
        {
            game.update(dt);
            if (game.isGameOver()) { currentState = GameState::Menu; }
        }

        // --- Rysowanie ---
        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu) { menu.draw(window); }
        else if (currentState == GameState::Playing) { game.render(window); }
        else if (currentState == GameState::Scores) { window.draw(wyniki); }
        window.display();
    }

    return 0;
}
