#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
    sf::Font m_font;
    std::vector<sf::Text> m_options;
    int m_selected = 0;

    void select(int id);

    public:
        Menu(float width, float height);
        void moveUp();
        void moveDown();
        void draw(sf::RenderTarget& target) const;

        int getSelectedItem() const { return m_selected; }
        const sf::Font& getFont() const { return m_font; }
};
