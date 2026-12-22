#include "Game.h"
#include "Balloon.h"
#include "Terrain.h"
#include "Wind.h"
#include "WindStreak.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>

void Game::update(float dt) {
    if (status != balloonStatus::Playing) { return; }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        balloon.setThrottle(1);
    } else {balloon.setThrottle(0);}
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        balloon.setSideThrottle(-1);
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        balloon.setSideThrottle(1);
    } else { balloon.setSideThrottle(0); }

    wind.update(dt);
    streakTimer -= dt;
    if (streakTimer <= 0) {
        streakTimer = 0.1;
        streaks.emplace_back(std::rand() %60, std::rand() % 36);
    }
    for (WindStreak& s: streaks) {
        s.update(dt, wind.getAccel());
    }
    streaks.erase(std::remove_if(streaks.begin(), streaks.end(),
        [](const WindStreak& s) { return s.isDead(); }), streaks.end());

    balloon.update(dt, wind.getAccel());
    balloon.keepInside(terrain.getWorldWidth());
    status = terrain.isBalloonLanded(balloon);
    if (status == balloonStatus::Crashed) {
        return;
    }
}

bool Game::saveToFile(const std::string& path){
    std::ofstream file(path);
    if(!file) {return false;}
    file << balloon.getX() << " " << balloon.getY() << " " << balloon.getFuel() << " "
        << balloon.getVx() << " " << balloon.getVy() << " " << wind.getAccel() << "\n";
    return true;
}

bool Game::loadFromFile(const std::string &path){
    std::ifstream file(path);
    if(!file) {return false;}

    float x, y, fuel, vx, vy, windAccel;
    if (!(file >> x >> y >> fuel >> vx >> vy >> windAccel)) {return false;};

    if (x > 60) {
        x = 60;
    } else if (x < 0) { x = 0;}
    if (y > 34.5) {
        y = 34.5;
    } else if (y < 0) { y = 0;}
    if (fuel > 100) {
        fuel = 100;
    } else if (fuel < 0) {
        fuel = 0;
    }
    if (windAccel > 1) {
        windAccel = 1;
    } else if (windAccel < -1) { windAccel = -1; }

    balloon = Balloon(x, y, fuel, vx, vy);
    wind = Wind(windAccel);
    status = balloonStatus::Playing;
    streaks.clear();
    return true;
}

void Game::render(sf::RenderTarget& target) {
    for (const WindStreak& s: streaks) {
        streakView.draw(target, s, wind.getAccel());
    }
    balloonView.draw(target, balloon);
    terrainView.draw(target);
}
