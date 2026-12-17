#include "Spaceship.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class SpaceshipView {
    sf::RectangleShape shape;
    static const int PIXELS_PER_METER = 20;

    public:
        SpaceshipView(const Spaceship& ship){
            shape.setSize({50, 100});
            shape.setOrigin({25, 50});
            shape.setPosition({ship.getX() * PIXELS_PER_METER, ship.getY() * PIXELS_PER_METER});
            shape.setFillColor(sf::Color::Blue);
        }

        void draw(sf::RenderTarget& target, const Spaceship& ship) {
            shape.setPosition({ship.getX() * PIXELS_PER_METER, ship.getY() * PIXELS_PER_METER});
            target.draw(shape);
        }

};
