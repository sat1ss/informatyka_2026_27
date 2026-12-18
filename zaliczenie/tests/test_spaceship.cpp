#include "../src/Spaceship.h"
#include <cassert>
#include <cstdlib>
#include <iostream>


void testFreeFall() {
    Spaceship G;
    for(int i = 0; i<60; i++) {
        G.update(1.f/60);
    }
    assert(std::abs(G.getVy() - 1.62) <= 0.01);
}

void testThrottleWithoutFuel() {
    Spaceship F(30, 2.5, 3);
    float firstSpeed;
    float secondSpeed;

    while (F.getFuel() > 0) {
        F.setThrottle(1);
        F.update(1.f/60);
    }

    firstSpeed = F.getVy();
    for(int i = 0; i<60; i++) {
        F.setThrottle(1);
        F.update(1.f/60);
    }
    secondSpeed = F.getVy();

    assert(firstSpeed < secondSpeed);
}

void testFuel(){
    Spaceship F;
    float frames = 0;

    while (F.getFuel() > 0) {
        F.setThrottle(1);
        F.update(1.f/60);
        frames ++;
    }

    for(int i = 0; i<10; i++) {
        F.setThrottle(1);
        F.update(1.f/60);
    }

    assert(std::abs(frames/60 - 30) < 0.1);
    assert(F.getFuel() >= 0);
}

void testSideEngine() {
    Spaceship S;

    for(int i = 0; i<60; i++) {
        S.setSideThrottle(-1);
        S.update(1.f/60);
    }

    assert(S.getFuel() < 100);
    assert(S.getVx() < 0);
}

void testThrottleLimiter() {
    Spaceship F;
    Spaceship S;
    Spaceship Z;
    Spaceship N;

    for(int i = 0; i<60; i++) {
        S.setThrottle(1);
        S.update(1.f/60);
    }

    for(int i = 0; i<60; i++) {
        F.setThrottle(5);
        F.update(1.f/60);
    }

    for(int i = 0; i<60; i++) {
        Z.setThrottle(0);
        Z.update(1.f/60);
    }

    for(int i = 0; i<60; i++) {
        N.setThrottle(-2);
        N.update(1.f/60);
    }

    assert(std::abs(S.getVy() - F.getVy()) < 0.01);
    assert(std::abs(Z.getVy() - N.getVy()) < 0.01);
}

int main() {
    testFreeFall();
    testFuel();
    testThrottleWithoutFuel();
    testSideEngine();
    testThrottleLimiter();

    std::cout << "Wszystkie testy przebiegły ok\n";
}
