#pragma once
#include "Spaceship.h"
#include "SpaceshipView.h"
#include "Terrain.h"
#include "TerrainView.h"
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>


class Game {
    Spaceship ship;
    SpaceshipView shipView;
    Terrain terrain;
    TerrainView terrainView;
    shipStatus status;

    public:
        Game() : shipView(ship), terrainView(terrain){
            status = shipStatus::Playing;
        };
        void update(float dt);
        void render(sf::RenderTarget& target);
        bool saveToFile(const std::string& path);
        bool loadFromFile(const std::string& path);
        bool isGameOver() const { return status != shipStatus::Playing; }
        bool isGameWon() const { return status == shipStatus::Landed; }
        const Spaceship& getShip() const { return ship; }
};
