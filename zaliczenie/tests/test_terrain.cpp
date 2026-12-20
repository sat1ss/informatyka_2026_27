#include "../src/Spaceship.h"
#include "../src/Terrain.h"
#include <cassert>
#include <iostream>

const Terrain t;
const float touchY = t.getWorldHeight() - t.getHeight() - Spaceship().getHeight()/2;
const float halfShip = Spaceship().getWidth() / 2;
const float halfPlatform = t.getWidth()/2;
const float safeLandingSpot = t.getWorldWidth() / 2;
const float leftEdge = safeLandingSpot - halfPlatform + halfShip;
const float rightEdge = safeLandingSpot + halfPlatform - halfShip;

void testSafeLanding() {
    Spaceship s(safeLandingSpot, touchY, 100, 0, 1.9);
    Spaceship b(safeLandingSpot, touchY + 0.1, 100, 0, 1.9);

    assert(t.isShipLanded(b) == shipStatus::Landed);
    assert(t.isShipLanded(s) == shipStatus::Landed);
}

void testPlaying() {
    Spaceship s(safeLandingSpot, touchY - 0.1, 100, 0, 1.64);
    assert(t.isShipLanded(s) == shipStatus::Playing);
}

void testTooFastVy() {
    Spaceship s(safeLandingSpot, touchY, 100, 0, 2.1);
    assert(t.isShipLanded(s) == shipStatus::Crashed);
}

void testTooFastVx() {
    Spaceship r(safeLandingSpot, touchY, 100, 1.1, 1.9);
    Spaceship l(safeLandingSpot, touchY, 100, -1.1, 1.9);
    assert(t.isShipLanded(r) == shipStatus::Crashed);
    assert(t.isShipLanded(l) == shipStatus::Crashed);
}

void testEdges() {
    Spaceship r(rightEdge, touchY, 100, 0, 1.9);
    Spaceship l(leftEdge, touchY, 100, 0, 1.9);

    assert(t.isShipLanded(r) == shipStatus::Landed);
    assert(t.isShipLanded(l) == shipStatus::Landed);
}

void testCrashedMissed() {
    Spaceship r(rightEdge + 0.1, touchY, 100, 0, 1.9);
    Spaceship l(leftEdge - 0.1, touchY, 100, 0, 1.9);

    assert(t.isShipLanded(r) == shipStatus::Crashed);
    assert(t.isShipLanded(l) == shipStatus::Crashed);

}
int main() {
    testSafeLanding();
    testPlaying();
    testTooFastVy();
    testTooFastVx();
    testEdges();
    testCrashedMissed();

    std::cout << "All terrain tests finished\n";
}
