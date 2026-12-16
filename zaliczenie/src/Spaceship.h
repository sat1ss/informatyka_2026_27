#pragma once
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Time.hpp>
#include <cstdlib>

class Spaceship {
    float x, y;
    float vx, vy;
    float fuel;
    sf::RectangleShape shape;
    static const int PIXELS_PER_METER = 20;

    float engineThrust = 0;
    float throttleLoad = 0;
    float sideEngineThrust = 0;
    float sideThrottleLoad = 0;


    void updateEngine(float dt) {
        const float maxAcceleration = 4;
        const float fuelConsumption = 100.f / 30;

        if (fuel > 0) {
            engineThrust = maxAcceleration * throttleLoad;
            fuel -= throttleLoad * dt * fuelConsumption;
            if (fuel < 0) { fuel = 0;}
        } else {
            engineThrust = 0;
        }
    }

    void updateSideEngine(float dt) {
        const float maxAcceleration = 2;
        const float fuelConsumption = 100.f / 50;

        if (fuel > 0) {
            sideEngineThrust = sideThrottleLoad * maxAcceleration;
            fuel -= std::abs(sideThrottleLoad) * fuelConsumption * dt;
            if (fuel < 0) { fuel = 0; }
        } else {
            sideEngineThrust = 0;
        }
    }


    public:
        Spaceship(float sX = 30, float sY = 2.5, float sVx = 0, float sVy = 0, float sFuel = 100) :
        x(sX), y(sY), vx(sVx), vy(sVy), fuel(sFuel){
            shape.setSize({50, 100});
            shape.setOrigin({25, 50});
            shape.setPosition({x * PIXELS_PER_METER, y * PIXELS_PER_METER});
            shape.setFillColor(sf::Color::Blue);
        };

        void update(float dt, float WindAx = 0) {
            const float gravity = 1.62;
            updateEngine(dt);
            updateSideEngine(dt);

            float ay = gravity - engineThrust;
            float ax = WindAx + sideEngineThrust;

            vx += ax * dt;
            vy += ay * dt;
            x += vx * dt;
            y += vy * dt;

            shape.setPosition({x * PIXELS_PER_METER, y * PIXELS_PER_METER});
        }


        void setThrottle(float tl) {
            if (tl > 1) {
                throttleLoad = 1;
            } else if (tl < 0) {
                throttleLoad = 0;
            } else { throttleLoad = tl; }
        }

        void setSideThrottle(float stl) {
            if (stl > 1) {
                sideThrottleLoad = 1;
            } else if (stl < -1) {
                sideThrottleLoad = -1;
            } else { sideThrottleLoad = stl; }
        }

        void draw(sf::RenderTarget& target) { target.draw(shape); }

        float getX() const {return x;}
        float getY() const {return y;}
        float getVx() const {return vx;}
        float getVy() const {return vy;}
        float getFuel() const {return fuel;}
};
