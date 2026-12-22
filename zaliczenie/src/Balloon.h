#pragma once
#include <cmath>

class Engine {
    float maxAcceleration;
    float maxFuelConsumption;

    float currentFuelConsumption = 0;
    float engineAccel = 0;

    public:
        Engine(float mA, float mFC) :
        maxAcceleration(mA), maxFuelConsumption(mFC){ };

        void updateEngine(float throttleLoad, float dt) {
            engineAccel = maxAcceleration * throttleLoad;
            currentFuelConsumption = maxFuelConsumption * std::abs(throttleLoad) * dt;
        }

        float getEngineAccel() const {return engineAccel; }
        float getFuelConsumption() const {return currentFuelConsumption; }
};

class Balloon {
    float x, y;
    float vx, vy;
    float fuel;
    float width = 2.5;
    float height = 5;
    Engine mainEngine;
    Engine sideEngine;

    float throttleLoad = 0;
    float sideThrottleLoad = 0;

    public:
        Balloon(float sX = 30, float sY = 2.5, float sFuel = 100, float sVx = 0, float sVy = 0) :
        x(sX), y(sY), vx(sVx), vy(sVy), fuel(sFuel), mainEngine(4, 100.f / 10), sideEngine(2, 100.f / 20) { };


        void update(float dt, float WindAx = 0) {
            const float gravity = 1.62;

            mainEngine.updateEngine(throttleLoad, dt);
            sideEngine.updateEngine(sideThrottleLoad, dt);
            fuel -= mainEngine.getFuelConsumption() + sideEngine.getFuelConsumption();


            if (fuel <= 0) {
                fuel = 0;
                mainEngine.updateEngine(0, 0);
                sideEngine.updateEngine(0, 0);
            }

            float ay = gravity - mainEngine.getEngineAccel();
            float ax = WindAx + sideEngine.getEngineAccel();

            vx += ax * dt;
            vy += ay * dt;
            x += vx * dt;
            y += vy * dt;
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

        void keepInside(float worldWidth){
            if (x > worldWidth - width/2) {
                x = worldWidth - width/2;
                vx = 0;
            } else if (x < width/2) {
                x = width/2;
                vx = 0;
            }
            if (y < height/2) {
                 y = height/2;
                 vy = 0;
            }
        }


        float getX() const {return x;}
        float getY() const {return y;}
        float getVx() const {return vx;}
        float getVy() const {return vy;}
        float getWidth() const {return width;}
        float getHeight() const {return height;}
        float getFuel() const {return fuel;}
};
