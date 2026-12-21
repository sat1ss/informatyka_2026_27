#include "../src/Balloon.h"
#include "../src/Terrain.h"
#include <cassert>
#include <iostream>

const Terrain t;
const float touchY = t.getWorldHeight() - t.getHeight() - Balloon().getHeight()/2;
const float halfBalloon = Balloon().getWidth() / 2;
const float halfPlatform = t.getWidth()/2;
const float safeLandingSpot = t.getWorldWidth() / 2;
const float leftEdge = safeLandingSpot - halfPlatform + halfBalloon;
const float rightEdge = safeLandingSpot + halfPlatform - halfBalloon;

void testSafeLanding() {
    Balloon s(safeLandingSpot, touchY, 100, 0, 1.9);
    Balloon b(safeLandingSpot, touchY + 0.1, 100, 0, 1.9);

    assert(t.isBalloonLanded(b) == balloonStatus::Landed);
    assert(t.isBalloonLanded(s) == balloonStatus::Landed);
}

void testPlaying() {
    Balloon s(safeLandingSpot, touchY - 0.1, 100, 0, 1.64);
    assert(t.isBalloonLanded(s) == balloonStatus::Playing);
}

void testTooFastVy() {
    Balloon s(safeLandingSpot, touchY, 100, 0, 2.1);
    assert(t.isBalloonLanded(s) == balloonStatus::Crashed);
}

void testTooFastVx() {
    Balloon r(safeLandingSpot, touchY, 100, 1.1, 1.9);
    Balloon l(safeLandingSpot, touchY, 100, -1.1, 1.9);
    assert(t.isBalloonLanded(r) == balloonStatus::Crashed);
    assert(t.isBalloonLanded(l) == balloonStatus::Crashed);
}

void testEdges() {
    Balloon r(rightEdge, touchY, 100, 0, 1.9);
    Balloon l(leftEdge, touchY, 100, 0, 1.9);

    assert(t.isBalloonLanded(r) == balloonStatus::Landed);
    assert(t.isBalloonLanded(l) == balloonStatus::Landed);
}

void testCrashedMissed() {
    Balloon r(rightEdge + 0.1, touchY, 100, 0, 1.9);
    Balloon l(leftEdge - 0.1, touchY, 100, 0, 1.9);

    assert(t.isBalloonLanded(r) == balloonStatus::Crashed);
    assert(t.isBalloonLanded(l) == balloonStatus::Crashed);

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
