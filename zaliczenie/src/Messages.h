#pragma once
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
class Messages {
    sf::Text win;
    sf::Text lose;
    sf::Text tutorial;

    public:
        Messages(const sf::Font& font):
        win(font, L"Gratulacje, udało ci się wylądować:)!\n\nESC - powrót do menu", 28),
        lose(font, L"Niestety nie tym razem:(\n\nESC - powrót do menu", 28),
        tutorial(font,
        L"CEL\n"
        L"Wyląduj miękko na niebieskiej platformie, zanim skończy się paliwo.\n\n"
        L"STEROWANIE\n"
        L"W / strzałka w górę       silnik główny\n"
        L"A / strzałka w lewo       lot w lewo\n"
        L"D / strzałka w prawo      lot w prawo\n"
        L"Z                         zapis stanu gry do pliku\n"
        L"P                         przełącznik sterownika PID\n"
        L"Esc                       powrót do menu\n\n"
        L"UDANE LĄDOWANIE\n"
        L"prędkość pionowa          poniżej 2 m/s\n"
        L"prędkość pozioma          poniżej 1 m/s\n"
        L"statek w całości nad platformą\n\n"
        L"ESC - powrót do menu" ,28)
        {
            win.setPosition({600.f, 230.f});
            const sf::FloatRect bW = win.getLocalBounds();
            win.setOrigin({bW.position.x + bW.size.x / 2.f, 20.f});
            const sf::FloatRect bL = lose.getLocalBounds();
            lose.setPosition({600.f, 230.f});
            lose.setOrigin({bL.position.x + bL.size.x / 2.f, 20.f});
            const sf::FloatRect bT = tutorial.getLocalBounds();
            tutorial.setPosition({600.f, 100.f});
            tutorial.setOrigin({bT.position.x + bT.size.x / 2.f, 20.f});
        }

        const sf::Text& getLose() const {return lose;}
        const sf::Text& getWin() const {return win;}
        const sf::Text& getTutorial() const {return tutorial;}
};
