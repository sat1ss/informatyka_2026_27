#pragma once
#include "Global.h"
#include "WindStreak.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <cstdlib>

class WindStreakView {
    sf::RectangleShape shape;
    public:
        WindStreakView(){
            shape.setFillColor(sf::Color(255,255,255, 80));
        }
        void draw(sf::RenderTarget& target, const WindStreak& streak, float windAccel) {
            shape.setSize({std::abs(windAccel) * 60, 2});
            shape.setPosition({streak.getX() * pixelsPerMeter, streak.getY() * pixelsPerMeter});
            target.draw(shape);
        }
};
