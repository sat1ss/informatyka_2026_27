#include "Menu.h"

// FONT_PATH jest ustawiane w CMakeLists.txt
Menu::Menu(float width, float height)
: m_font(FONT_PATH) {
    const std::vector<sf::String> napisy = {L"Nowa gra", L"Wyniki", L"Wyjście"};

    for (std::size_t i = 0; i < napisy.size(); i++) {
        sf::Text tekst(m_font, napisy[i], 40);
        const sf::FloatRect b = tekst.getLocalBounds();
        tekst.setOrigin({b.position.x + b.size.x / 2.f, 20.f});
        tekst.setPosition({width / 2.f, height / (napisy.size() + 1) * (i + 1)});
        m_pozycje.push_back(tekst);
    }
    zaznacz(0);
}

void Menu::zaznacz(int indeks) {
    m_pozycje[m_wybrana].setFillColor(sf::Color::White);
    m_wybrana = indeks;
    m_pozycje[m_wybrana].setFillColor(sf::Color::Red);
}

void Menu::moveUp() {
    if (m_wybrana > 0) { zaznacz(m_wybrana - 1); }
}

void Menu::moveDown() {
    if (m_wybrana + 1 < static_cast<int>(m_pozycje.size())) { zaznacz(m_wybrana + 1); }
}

void Menu::draw(sf::RenderTarget& target) const {
    for (const auto& tekst : m_pozycje) { target.draw(tekst); }
}
