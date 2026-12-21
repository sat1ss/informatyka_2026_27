#pragma once
#include "Balloon.h"
#include "Terrain.h"
#include "Wind.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <cstdlib>
#include <ios>
#include <sstream>
#include <iomanip>

class HUD {
    sf::Text textVx;
    sf::Text textVy;
    sf::Text textX;
    sf::Text textY;
    sf::Text textFuel;
    sf::Text textWind;

    public:
        HUD(const sf::Font& font): textVx(font, "0",24), textVy(font, "0", 24),
        textX(font, "0", 24), textY(font, "0", 24),textFuel(font, "0", 24), textWind(font, "0", 24){
            textVx.setPosition({1000.f, 0.f});
            textVy.setPosition({0.f, 0.f});
            textX.setPosition({1000.f, 30.f});
            textY.setPosition({0.f, 30.f});
            textFuel.setPosition({500.f, 0.f});
            textWind.setPosition({500.f, 30.f});
        }

        void update(const Balloon& balloon, const Terrain& terrain, const Wind& wind){
            std::ostringstream helpVx, helpVy, helpFuel, helpX, helpY, helpWind;
            float overGroundHight = std::max(0.f ,terrain.getWorldHeight() - balloon.getY() - balloon.getHeight()/2.f - terrain.getHeight());
            helpVx << std::fixed << std::setprecision(1) << "vx: " << balloon.getVx() << " m/s";
            helpVy << std::fixed << std::setprecision(1) << "vy: " << balloon.getVy() << " m/s";
            helpX << std::fixed << std::setprecision(1) << "x: " << balloon.getX() - 30 << " m";
            helpY << std::fixed << std::setprecision(1) << "y: " << overGroundHight << " m";
            helpFuel << std::fixed << std::setprecision(1) << "paliwo: " << balloon.getFuel() << " %";
            helpWind << std::fixed << std::setprecision(1) << "wiatr: " << wind.getAccel() << " m/s^2";

            textVx.setString(helpVx.str());
            textVy.setString(helpVy.str());
            textX.setString(helpX.str());
            textY.setString(helpY.str());
            textFuel.setString(helpFuel.str());
            textWind.setString(helpWind.str());

            if(std::abs(balloon.getVx()) >= 1) {
                textVx.setFillColor(sf::Color::Red);
            } else {
                textVx.setFillColor(sf::Color::Green);
            }

            if(balloon.getVy() >= 2) {
                textVy.setFillColor(sf::Color::Red);
            } else {
                textVy.setFillColor(sf::Color::Green);
            }

        }

        void draw(sf::RenderTarget& target, const Balloon& balloon, const Terrain& terrain, const Wind& wind) {
            update(balloon, terrain, wind);
            target.draw(textVx);
            target.draw(textVy);
            target.draw(textX);
            target.draw(textY);
            target.draw(textFuel);
            target.draw(textWind);
        }
};
