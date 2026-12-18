#pragma once
#include "Spaceship.h"
#include "SpaceshipView.h"
#include <SFML/Graphics/RenderTarget.hpp>

class Game {
    Spaceship ship;
    SpaceshipView shipView;
    bool gameOver = false;

    public:
        Game();
        void update(float dt, int iterations);
        void render(sf::RenderTarget& target);
        bool isGameOver() const { return gameOver; }
};
