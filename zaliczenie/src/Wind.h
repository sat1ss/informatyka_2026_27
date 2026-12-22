#pragma once
#include <cstdlib>

class Wind {
    float accel = 0;
    float target = 0;
    float timeLeft = 0;

    public:
        Wind(float sA = 0): accel(sA){

        }
        void update(float dt) {
            timeLeft -= dt;
            if (timeLeft <= 0) {
                timeLeft = 3;
                target = (std::rand() % 201 - 100)/ 100.f;
            }
            accel += (target - accel) * dt;
        }

        float getAccel() const { return accel; }
};
