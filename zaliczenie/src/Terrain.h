#pragma once
#include <cmath>
#include "Balloon.h"

enum class balloonStatus { Playing, Landed, Crashed};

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


        balloonStatus isBalloonLanded(const Balloon& balloon) const {
            float leftCorner = xPosition - width/2;
            float rightCorner = xPosition + width/2;
            float balloonLeftCorner = balloon.getX() - balloon.getWidth()/2;
            float balloonRightCorner = balloon.getX() + balloon.getWidth()/2;
            float balloonBottom = balloon.getY() + balloon.getHeight()/2;

            if (balloonBottom >= groundLevel) {
                if ((std::abs(balloon.getVx()) < 1.f && std::abs(balloon.getVy()) < 2.f)
                    && (leftCorner <= balloonLeftCorner && rightCorner >= balloonRightCorner)) {
                    return balloonStatus::Landed;
                }
                return balloonStatus::Crashed;
            }
            return balloonStatus::Playing;
        }

        float getWidth() const { return width; }
        float getHeight() const { return height; }
        float getWorldWidth() const { return worldWidth; }
        float getWorldHeight() const { return worldHeight; }
        float getXPosition() const { return xPosition; }
        float getYPosition() const { return yPosition; }
};
