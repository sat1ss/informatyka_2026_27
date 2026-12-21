#pragma once

class WindStreak {
    float x, y;
    float lifetime = 2;

    public:
        WindStreak(float sX, float sY): x(sX), y(sY){

        }
        void update(float dt, float windAccel) {
            lifetime -= dt;
            x += 10 * windAccel * dt;
        }

        bool isDead() const { return (lifetime <= 0);}
        float getX() const { return x; }
        float getY() const { return y; }
};
