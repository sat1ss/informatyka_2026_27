#pragma once
#include "Spaceship.h"
#include "Global.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class SpaceshipView {
    sf::RectangleShape shape;

    public:
        SpaceshipView(const Spaceship& ship){
            shape.setSize({ship.getWidth() * pixelsPerMeter, ship.getHeight() * pixelsPerMeter});
            shape.setOrigin({(ship.getWidth() * pixelsPerMeter)/2, (ship.getHeight() * pixelsPerMeter)/2});
            shape.setFillColor(sf::Color::Blue);
        }

        void draw(sf::RenderTarget& target, const Spaceship& ship) {
            shape.setPosition({ship.getX() * pixelsPerMeter, ship.getY() * pixelsPerMeter});
            target.draw(shape);
        }

};
