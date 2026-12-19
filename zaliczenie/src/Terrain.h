#pragma once
#include <cstdlib>
#include "Spaceship.h"

enum class shipStatus { Playing, Landed, Crashed};

class Terrain {
    float width, height;
    float xPosition, yPosition;
    float worldHeight, worldWidth;
    float groundLevel;

    public:
        Terrain(float sW = 10, float sH = 2, float sWH = 40, float sWW = 60) :
        width(sW), height(sH), worldHeight(sWH), worldWidth(sWW){
            xPosition = worldWidth/2;
            yPosition = worldHeight - height/2;
            groundLevel = worldHeight - height;
        }


        shipStatus isShipLanded(const Spaceship& ship) const {
            float leftCorner = xPosition - width/2;
            float rightCorner = xPosition + width/2;
            float shipLeftCorner = ship.getX() - ship.getWidth()/2;
            float shipRightCorner = ship.getX() + ship.getWidth()/2;
            float shipBottom = ship.getY() + ship.getHeight()/2;

            if (shipBottom >= groundLevel) {
                if ((std::abs(ship.getVx()) < 1.f && std::abs(ship.getVy()) < 2.f)
                    && (leftCorner <= shipLeftCorner && rightCorner >= shipRightCorner)) {
                    return shipStatus::Landed;
                }
                return shipStatus::Crashed;
            }
            return shipStatus::Playing;
        }

        float getWidth() const { return width; }
        float getHeight() const { return height; }
        float getWorldWidth() const { return worldWidth; }
        float getWorldHeight() const { return worldHeight; }
        float getXPosition() const { return xPosition; }
        float getYPosition() const { return yPosition; }
};
