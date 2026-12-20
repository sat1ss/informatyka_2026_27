#pragma once
#include "Spaceship.h"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <ios>
#include <sstream>
#include <iomanip>

class HUD {
    sf::Text textVx;
    sf::Text textVy;
    sf::Text textFuel;
//    sf::Text textX;
//    sf::Text textY;

    public:
        HUD(const sf::Font& font): textVx(font, L"0",24), textVy(font, L"0", 24), textFuel(font, L"0", 24){
            textVx.setPosition({1000.f, 700.f});
            textVy.setPosition({0.f, 700.f});
            textFuel.setPosition({0.f, 670.f});
        }

        void update(const Spaceship& ship){
            std::ostringstream helpVx, helpVy, helpFuel;
            helpVx << std::fixed << std::setprecision(1) << "vx: " << ship.getVx() << " m/s";
            helpVy << std::fixed << std::setprecision(1) << "vy: " << ship.getVy() << " m/s";
            helpFuel << std::fixed << std::setprecision(1) << "paliwo: " << ship.getFuel() << " %";

            textVx.setString(helpVx.str());
            textVy.setString(helpVy.str());
            textFuel.setString(helpFuel.str());
        }

        void draw(sf::RenderTarget& target, const Spaceship& ship) {
            update(ship);
            target.draw(textVx);
            target.draw(textVy);
            target.draw(textFuel);
        }
};
