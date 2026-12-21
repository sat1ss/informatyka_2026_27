#pragma once
#include "Balloon.h"
#include "BalloonView.h"
#include "Terrain.h"
#include "TerrainView.h"
#include "Wind.h"
#include "WindStreakView.h"
#include "WindStreak.h"
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <vector>


class Game {
    Balloon balloon;
    BalloonView balloonView;
    Terrain terrain;
    TerrainView terrainView;
    balloonStatus status;
    Wind wind;
    std::vector<WindStreak> streaks;
    WindStreakView streakView;
    float streakTimer = 0;

    public:
        Game() : balloonView(balloon), terrainView(terrain){
            status = balloonStatus::Playing;
        };
        void update(float dt);
        void render(sf::RenderTarget& target);
        bool saveToFile(const std::string& path);
        bool loadFromFile(const std::string& path);
        bool isGameOver() const { return status != balloonStatus::Playing; }
        bool isGameWon() const { return status == balloonStatus::Landed; }

        const Balloon& getBalloon() const { return balloon; }
        const Terrain& getTerrain() const { return terrain; }
        const Wind& getWind() const { return wind; }
};
