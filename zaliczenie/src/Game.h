#pragma once
#include "Spaceship.h"
#include "SpaceshipView.h"
#include "Terrain.h"
#include "TerrainView.h"
#include <SFML/Graphics/RenderTarget.hpp>

class Game {
    Spaceship ship;
    SpaceshipView shipView;
    Terrain terrain;
    TerrainView terrainView;
    bool gameOver = false;

    public:
        Game() : shipView(ship), terrainView(terrain){};
        void update(float dt, int iterations);
        void render(sf::RenderTarget& target);
        bool isGameOver() const { return gameOver; }
};
