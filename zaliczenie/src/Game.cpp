#include "Game.h"
#include "Balloon.h"
#include "Terrain.h"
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
    balloon.update(dt, wind.getAccel());
    status = terrain.isBalloonLanded(balloon);
    if (status == balloonStatus::Crashed) {
        return;
    }
}

bool Game::saveToFile(const std::string& path){
    std::ofstream file(path);
    if(!file) {return false;}
    file << balloon.getX() << " " << balloon.getY() << " " << balloon.getFuel() << " " << balloon.getVx() << " " << balloon.getVy() << "\n";
    return true;
}

bool Game::loadFromFile(const std::string &path){
    std::ifstream file(path);
    if(!file) {return false;}

    float x, y, fuel, vx, vy;
    if (!(file >> x >> y >> fuel >> vx >> vy)) {return false;};

    balloon = Balloon(x, y, fuel, vx, vy);
    status = balloonStatus::Playing;
    return true;
}

void Game::render(sf::RenderTarget& target) {
    balloonView.draw(target, balloon);
    terrainView.draw(target);
}
