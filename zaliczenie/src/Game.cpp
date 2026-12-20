#include "Game.h"
#include "Spaceship.h"
#include "Terrain.h"


void Game::update(float dt, int iterations) {
    if (status != shipStatus::Playing) { return; }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        ship.setThrottle(1);
    } else {ship.setThrottle(0);}
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        ship.setSideThrottle(-1);
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        ship.setSideThrottle(1);
    } else { ship.setSideThrottle(0); }

    ship.update(dt);
    status = terrain.isShipLanded(ship);
    if (status == shipStatus::Crashed) {
        return;
    }

    if (iterations == 20) {
        std::cout << "Spaceship position: x= " << ship.getX() << " y= " << ship.getY() << "\n";
        std::cout << "Spaceship speed: vx= " << ship.getVx() << " vy= " << ship.getVy() << "\n";
        std::cout << "Spaceship fuel= " << ship.getFuel() << "\n";
    }
}

bool Game::saveToFile(const std::string& path){
    std::ofstream file(path);
    if(!file) {return false;}
    file << ship.getX() << " " << ship.getY() << " " << ship.getFuel() << " " << ship.getVx() << " " << ship.getVy() << "\n";
    return true;
}

bool Game::loadFromFile(const std::string &path){
    std::ifstream file(path);
    if(!file) {return false;}

    float x, y, fuel, vx, vy;
    if (!(file >> x >> y >> fuel >> vx >> vy)) {return false;};

    ship = Spaceship(x, y, fuel, vx, vy);
    status = shipStatus::Playing;
    return true;
}

void Game::render(sf::RenderTarget& target) {
    shipView.draw(target, ship);
    terrainView.draw(target);
}
