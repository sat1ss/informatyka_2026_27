#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
    sf::Font m_font;
    std::vector<sf::Text> m_pozycje;
    int m_wybrana = 0;

    void zaznacz(int indeks);

    public:
        Menu(float width, float height);
        void moveUp();
        void moveDown();
        void draw(sf::RenderTarget& target) const;

        int getSelectedItem() const { return m_wybrana; }
        const sf::Font& getFont() const { return m_font; }
};
