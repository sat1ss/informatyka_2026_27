#pragma once
#include <cstdlib>

class Spaceship {
    float x, y;
    float vx, vy;
    float fuel;

    float engineThrust = 0;
    float throttleLoad = 0;
    float sideEngineAccel = 0;
    float sideThrottleAccel = 0;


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
            sideEngineAccel = sideThrottleAccel * maxAcceleration;
            fuel -= std::abs(sideThrottleAccel) * fuelConsumption * dt;
            if (fuel < 0) { fuel = 0; }
        } else {
            sideEngineAccel = 0;
        }
    }


    public:
        Spaceship(float sX = 30, float sY = 2.5, float sVx = 0, float sVy = 0, float sFuel = 100) :
        x(sX), y(sY), vx(sVx), vy(sVy), fuel(sFuel){ };

        void update(float dt, float WindAx = 0) {
            const float gravity = 1.62;

            if(dt > 0.05) { dt = 0.05; }
            updateEngine(dt);
            updateSideEngine(dt);

            float ay = gravity - engineThrust;
            float ax = WindAx + sideEngineAccel;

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
                sideThrottleAccel = 1;
            } else if (stl < -1) {
                sideThrottleAccel = -1;
            } else { sideThrottleAccel = stl; }
        }

        float getX() const {return x;}
        float getY() const {return y;}
        float getVx() const {return vx;}
        float getVy() const {return vy;}
        float getFuel() const {return fuel;}
};
