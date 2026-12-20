#include "Menu.h"

Menu::Menu(float width, float height)
: m_font(FONT_PATH) {
    const std::vector<sf::String> captions = {L"Nowa gra", L"Wczytaj grę", L"Przypisane klawisze", L"Wyjście"};

    for (std::size_t i = 0; i < captions.size(); i++) {
        sf::Text text(m_font, captions[i], 40);
        const sf::FloatRect b = text.getLocalBounds();
        text.setOrigin({b.position.x + b.size.x / 2.f, 20.f});
        text.setPosition({width / 2.f, height / (captions.size() + 1) * (i + 1)});
        m_options.push_back(text);
    }
    select(0);
}

void Menu::select(int id) {
    m_options[m_selected].setFillColor(sf::Color::White);
    m_selected = id;
    m_options[m_selected].setFillColor(sf::Color::Red);
}

void Menu::moveUp() {
    if (m_selected > 0) { select(m_selected - 1); }
}

void Menu::moveDown() {
    if (m_selected + 1 < static_cast<int>(m_options.size())) { select(m_selected + 1); }
}

void Menu::draw(sf::RenderTarget& target) const {
    for (const auto& captions : m_options) { target.draw(captions); }
}
