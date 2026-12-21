#pragma once
#include "Terrain.h"
#include "Global.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class TerrainView {
    sf::RectangleShape platform;
    sf::RectangleShape grass;

    public:
        TerrainView(const Terrain& terrain){
            platform.setSize({terrain.getWidth() * pixelsPerMeter, terrain.getHeight() * pixelsPerMeter});
            grass.setSize({terrain.getWorldWidth()* pixelsPerMeter, terrain.getHeight() * pixelsPerMeter});

            platform.setOrigin({(terrain.getWidth() / 2) * pixelsPerMeter, (terrain.getHeight() / 2) * pixelsPerMeter});
            grass.setOrigin({(terrain.getWorldWidth() / 2) * pixelsPerMeter, (terrain.getHeight() / 2) * pixelsPerMeter});

            platform.setPosition({terrain.getXPosition() * pixelsPerMeter, terrain.getYPosition() * pixelsPerMeter});
            grass.setPosition({terrain.getXPosition() * pixelsPerMeter, terrain.getYPosition() * pixelsPerMeter});

            platform.setFillColor(sf::Color::Cyan);
            platform.setOutlineThickness(-5);
            platform.setOutlineColor(sf::Color::Black);
            grass.setFillColor(sf::Color::Green);
        }

        void draw(sf::RenderTarget& target){
            target.draw(grass);
            target.draw(platform);
        }

};
